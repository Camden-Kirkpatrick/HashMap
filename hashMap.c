#include "hashMap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initHashMap(HashMap* hm , size_t size, size_t valueSize, void (*printFunc)(const void*, const void*))
{
    hm->size = size;
    hm->keys = calloc(hm->size, sizeof *hm->keys);
    hm->valueSize = valueSize;
    hm->printFunc = printFunc;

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

size_t hashFunction(HashMap* hm, const char* key)
{
    size_t i = 0;
    size_t total = 0;

    while (key[i] != '\0')
        total += (unsigned char)key[i++]; total += (unsigned char)key[i++]; // char may be signed, so characters like 'é' would be negative and make total (size_t) wrap

    return total % hm->size;
}

void insert(HashMap* hm, const char* key, const void* value)
{
    size_t index = hashFunction(hm, key);

    char* keyCopy = strdup(key);  // Own copy of the key, so later changes to the caller's buffer can't affect it
    if (keyCopy == NULL)
    {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }

    free(hm->keys[index]);

    hm->keys[index] = keyCopy;

    void* valueCopy = malloc(hm->valueSize);
    if (valueCopy == NULL)
    {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }

    memcpy(valueCopy, value, hm->valueSize);

    free(hm->values[index]);

    hm->values[index] = valueCopy;
}

// void print(HashMap* hm)
// {
//     for (int i = 0; i < hm->size; i++)
//     {
//         if (hm->keys[i] == NULL)
//             printf("EMPTY\n");
//         else
//             printf("%s : %d\n", hm->keys[i], hm->values[i]);
//     }
//     printf("\n");
// }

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

// void getValue(HashMap* hm, char* key, int* value)
// {
//     int index = hashFunction(hm, key);

//     if (hm->keys[index] == NULL ||
//         strcmp(hm->keys[index], key) != 0)
//     {
//         printf("The key '%s' does not exist\n\n", key);
//     }
//     else
//     {
//         *value = hm->values[index];
//         printf("The key '%s' has the value '%d'\n\n", key, *value);
//     }
// }

void deleteKey(HashMap* hm, const char* key)
{
    size_t index = hashFunction(hm, key);

    if (hm->keys[index] == NULL ||
        strcmp(hm->keys[index], key) != 0)
    {
        printf("The key '%s' does not exist\n\n", key);
    }
    else
    {
        free(hm->keys[index]);
        hm->keys[index] = NULL;

        free(hm->values[index]);
        hm->values[index] = NULL;

        printf("Deleted '%s'\n\n", key);
    }
}