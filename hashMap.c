#include "hashMap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool initHashMap(HashMap* hm , size_t capacity, size_t keySize, size_t valueSize,
                 void (*printFunc)(const void*, const void*),
                 size_t (*hashFunc)(const void*),
                 void* (*copyKeyFunc)(const void*),
                 void* (*copyValueFunc)(const void*),
                 bool (*compKeyFunc)(const void*, const void*)
                )
{
    if (capacity == 0)
    {
        fprintf(stderr, "Capacity must be a positive value\n\n");
        return false;
    }

    hm->capacity = capacity;
    hm-> size = 0;
    hm->keySize = keySize;
    hm->valueSize = valueSize;
    hm->printFunc = printFunc;
    hm->hashFunc = hashFunc;
    hm->copyKeyFunc = copyKeyFunc;
    hm->copyValueFunc = copyValueFunc;
    hm->compKeyFunc = compKeyFunc;

    hm->keys = calloc(hm->capacity, sizeof *hm->keys);
    if (hm->keys == NULL)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    hm->values = calloc(hm->capacity, sizeof *hm->values);
    if (hm->values == NULL)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    hm->bucketStates = calloc(hm->capacity, sizeof *hm->bucketStates);
    if (hm->bucketStates == NULL)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    return true;
}

size_t hashFunction(HashMap* hm, const void* key)
{
    size_t index =  hm->hashFunc(key);
    return index % hm->capacity;
}

void rehash(HashMap* hm)
{
    // The old hash map is full, so allocate more space
    size_t oldCapacity = hm->capacity;
    hm->capacity *= 2;

    void** newKeys = calloc(hm->capacity, sizeof *hm->keys);
    if (newKeys == NULL && hm->capacity > 0)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    void** newValues = calloc(hm->capacity, sizeof *hm->values);
    if (newValues == NULL && hm->capacity > 0)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    BucketState* newBucketStates = calloc(hm->capacity, sizeof *hm->bucketStates);
    if (newBucketStates == NULL && hm->capacity > 0)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    // Rehash the old keys, and move the old keys and values to their new position
    for (size_t i = 0; i < oldCapacity; i++)
    {
        size_t index = hashFunction(hm, hm->keys[i]);

        // Hash collision, so keep moving forward until we find an empty spot
        while (newBucketStates[index] == FULL)
        {
            if (index == hm->capacity - 1)
                index = 0;
            else
                index++;
        }

        // Copy the old keys and values to the correct spot
        newKeys[index] = hm->keys[i];
        newValues[index] = hm->values[i];
        newBucketStates[index] = FULL;
    }

    free(hm->keys);
    free(hm->values);
    free(hm->bucketStates);

    // Use the new keys and values
    hm->keys = newKeys;
    hm->values = newValues;
    hm->bucketStates = newBucketStates;
}

InsertState insert(HashMap* hm, const void* key, const void* value)
{
    InsertState returnStatus = NORMAL_INSERT;
    size_t index = hashFunction(hm, key);

    void* tempValue = NULL;
    if (getValue(hm, key, &tempValue))
        return KEY_EXISTS;

    if (hm->bucketStates[index] == FULL)
        returnStatus = COLLISION;

    // Hash collision
    while (hm->bucketStates[index] == FULL)
    {
        // Allocate more space when the hash map is full, and rehash the keys
        if (hm->size == hm->capacity)
        {
            rehash(hm);
            returnStatus = REHASH;
            index = hashFunction(hm, key); // The updated index for the key we're inserting
            if (hm->bucketStates[index] == EMPTY) // We can safely insert the key and value into this spot
                break;
        }
        // Wrap back around to the start to search for an empty space for insertion
        if (index == hm->capacity - 1)
            index = 0;
        else
            index++; // Look at the next spot
    }

    void* keyCopy = NULL;
    // If no copy function is provided, just malloc + memcpy (same for values)
    if (hm->copyKeyFunc == NULL)
    {
        keyCopy = malloc(hm->keySize);
        if (keyCopy == NULL)
        {
            fprintf(stderr, "Out of memory\n");
            exit(EXIT_FAILURE);
        }

        memcpy(keyCopy, key, hm->keySize);
    }
    else
    {
        keyCopy = hm->copyKeyFunc(key);
        if (keyCopy == NULL)
        {
            fprintf(stderr, "Out of memory\n");
            exit(EXIT_FAILURE);
        }
    }

    free(hm->keys[index]);
    hm->keys[index] = keyCopy;

    void* valueCopy = NULL;

    if (hm->copyValueFunc == NULL)
    {
        valueCopy = malloc(hm->valueSize);
        if (valueCopy == NULL)
        {
            fprintf(stderr, "Out of memory\n");
            exit(EXIT_FAILURE);
        }

        memcpy(valueCopy, value, hm->valueSize);
    }
    else
    {
        valueCopy = hm->copyValueFunc(value);
        if (valueCopy == NULL)
        {
            fprintf(stderr, "Out of memory\n");
            exit(EXIT_FAILURE);
        }
    }

    free(hm->values[index]);

    hm->values[index] = valueCopy;
    hm->bucketStates[index] = FULL;
    hm->size++;

    return returnStatus;
}

void print(HashMap* hm)
{
    for (size_t i = 0; i < hm->capacity; i++)
    {
        if (hm->bucketStates[i] == EMPTY)
            printf("EMPTY\n");
        else if (hm->bucketStates[i] == DELETED)
            printf("DELETED\n");
        else
            hm->printFunc(hm->keys[i], hm->values[i]);
    }
    printf("\n");
}

bool getValue(HashMap* hm, const void* key, void** value)
{
    size_t index = hashFunction(hm, key);

    size_t originalIndex = index;
    while (true)
    {
        if (hm->bucketStates[index] == EMPTY)
        {
            *value = NULL;
            return false;
        }

        if (hm->bucketStates[index] == FULL)
        {
            // Key found at the current index
            if (hm->compKeyFunc(hm->keys[index], key))
                break;
        }

        // Keep searching
        if (index == hm->capacity - 1)
            index = 0;
        else
            index++;

        // We already checked this position, so stop looking
        if (index == originalIndex)
        {
            *value = NULL;
            return false;
        }
    }

    *value = hm->values[index];
    return true;
}

void deleteKey(HashMap* hm, const void* key)
{
    size_t index = hashFunction(hm, key);

    size_t originalIndex = index;
    while (true)
    {
        if (hm->bucketStates[index] == EMPTY)
        {
            printf("The key does not exist\n\n");
            return;
        }

        if (hm->bucketStates[index] == FULL)
        {
            if (hm->compKeyFunc(hm->keys[index], key))
            {
                free(hm->keys[index]);
                free(hm->values[index]);

                hm->keys[index] = NULL;
                hm->values[index] = NULL;
                hm->bucketStates[index] = DELETED;
                hm->size--;
                return;
            }
        }

        if (index == hm->capacity - 1)
            index = 0;
        else
            index++;

        if (index == originalIndex)
        {
            printf("The key does not exist\n\n");
            return;
        }
    }
}

void freeHashMap(HashMap* hm)
{
    for (size_t i = 0; i < hm->capacity; i++)
    {
        free(hm->keys[i]);
        free(hm->values[i]);
    }
    free(hm->keys);
    free(hm->values);
    free(hm->bucketStates);
    hm->keys = NULL;
    hm->values = NULL;
    hm->bucketStates = NULL;
    hm->capacity = 0;
    hm->size = 0;
}