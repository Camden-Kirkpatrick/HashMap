#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashMap.h"

#define INITIAL_SIZE 10

void initHashMap(HashMap* hm , size_t size, void (*printFunc)(const void*, const void*))
{
    hm->size = size;
    hm->keys = calloc(hm->size, sizeof *hm->keys);
    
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

int hashFunction(HashMap* hm, const char* key)
{
    int i = 0;
    int total = 0;

    while (key[i] != '\0')
        total += (int)key[i++];

    return total % hm->size;
}

void insert(HashMap* hm, char* key, void* value)
{
    int index = hashFunction(hm, key);

    char* keyCopy = strdup(key);  // own copy of the key, so later changes to the caller's buffer can't affect it
    if (keyCopy == NULL)
    {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }

    free(hm->keys[index]);

    hm->keys[index] = keyCopy;
    hm->values[index] = value;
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
    for (int i = 0; i < hm->size; i++)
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

void deleteKey(HashMap* hm, char* key)
{
    int index = hashFunction(hm, key);

    if (hm->keys[index] == NULL ||
        strcmp(hm->keys[index], key) != 0)
    {
        printf("The key '%s' does not exist\n\n", key);
    }
    else
    {
        free(hm->keys[index]);
        hm->keys[index] = NULL;

        printf("Deleted '%s'\n\n", key);
    }
}

void print_string_int(const void* key, const void* value)
{
    printf("%s : %d\n", (const char *)key, *(const int*)value);
}

void print_string_string(const void* key, const void* value)
{
    printf("%s : %s\n", (const char *)key, (const char *)value);
}

int main(void)
{
    HashMap hm;
    initHashMap(&hm, INITIAL_SIZE, print_string_int);

    HashMap hm2;
    initHashMap(&hm2, INITIAL_SIZE, print_string_string);

    // insert(&hm, "abc", 50);
    // insert(&hm, "def", 100);

    // User input
    char buf[32];
    for (int i = 0; i < 2; i++)
    {
        scanf("%31s", buf);
        insert(&hm, buf, &i);
    }

    print(&hm);

    // for (int i = 0; i < 2; i++)
    // {
    //     scanf("%31s", buf);
    //     insert(&hm2, buf, "abc");
    // }

    // print(&hm2);

    // char* key = "abc";
    // int value = 0;
    // getValue(&hm, key, &value);

    // key = "xyz";
    // value = 0;
    // getValue(&hm, key, &value);
    
    // key = "abc";
    // deleteKey(&hm, key);
    
    // print(&hm);

    for (int i = 0; i < hm.size; i++)
        free(hm.keys[i]);
    free(hm.keys);
    free(hm.values);
    hm.keys = NULL;
    hm.values = NULL;

    return 0;
}