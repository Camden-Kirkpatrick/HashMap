#include "hashMap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initHashMap(HashMap* hm , size_t size, size_t keySize, size_t valueSize,
                 void (*printFunc)(const void*, const void*),
                 size_t (*hashFunc)(const void*),
                 void* (*copyKeyFunc)(const void*),
                 void* (*copyValueFunc)(const void*),
                 bool (*compKeyFunc)(const void*, const void*)
                )
{
    hm->size = size;
    hm->keys = calloc(hm->size, sizeof *hm->keys);
    hm->keySize = keySize;
    hm->valueSize = valueSize;
    hm->printFunc = printFunc;
    hm->hashFunc = hashFunc;
    hm->copyKeyFunc = copyKeyFunc;
    hm->copyValueFunc = copyValueFunc;
    hm->compKeyFunc = compKeyFunc;

    if (hm->keys == NULL && hm->size > 0)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    hm->values = calloc(hm->size, sizeof *hm->values);

    if (hm->values == NULL && hm->size > 0)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
}

size_t hashFunction(HashMap* hm, const void* key)
{
    size_t index =  hm->hashFunc(key);
    return index % hm->size;
}

void insert(HashMap* hm, const void* key, const void* value)
{
    size_t index = hashFunction(hm, key);

    void* keyCopy = NULL;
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
}

void print(HashMap* hm)
{
    for (size_t i = 0; i < hm->size; i++)
    {
        if (hm->keys[i] == NULL)
            printf("EMPTY\n");
        else
            hm->printFunc(hm->keys[i], hm->values[i]);
    }
    printf("\n");
}

bool getValue(HashMap* hm, const void* key, void** value)
{
    int index = hashFunction(hm, key);

    if (hm->keys[index] == NULL ||
        strcmp(hm->keys[index], key) != 0)
    {
        *value = NULL;
        return false;
    }
    
    *value = hm->values[index];
    return true;
}

void deleteKey(HashMap* hm, const void* key)
{
    size_t index = hashFunction(hm, key);

    if (hm->keys[index] == NULL)
        printf("The key does not exist\n\n");
    else if (!(hm->compKeyFunc(hm->keys[index], key)))
        printf("The key does not exist\n\n");
    else
    {
        free(hm->keys[index]);
        hm->keys[index] = NULL;

        free(hm->values[index]);
        hm->values[index] = NULL;

        printf("Deleted '%s'\n\n", key);
    }
}

void freeHashMap(HashMap* hm)
{
    for (size_t i = 0; i < hm->size; i++)
    {
        free(hm->keys[i]);
        free(hm->values[i]);
    }
    free(hm->keys);
    free(hm->values);
    hm->keys = NULL;
    hm->values = NULL;
    hm->size = 0;
}