#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_SIZE 5

typedef struct
{
    size_t numBuckets;
    char** keyBuckets;
    int* valueBuckets;
} HashMap;

void initHashMap(HashMap* hm , size_t numBuckets)
{
    hm->numBuckets = numBuckets;
    hm->keyBuckets = calloc(hm->numBuckets, sizeof *hm->keyBuckets);

    if (hm->keyBuckets == NULL && hm->numBuckets > 0)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    hm->valueBuckets = calloc(hm->numBuckets, sizeof *hm->valueBuckets);

    if (hm->valueBuckets == NULL && hm->numBuckets > 0)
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

    return total % hm->numBuckets;
}

void insert(HashMap* hm, char* key, int value)
{
    int index = hashFunction(hm, key);

    hm->keyBuckets[index] = key;
    hm->valueBuckets[index] = value;
}

void print(HashMap* hm)
{
    for (int i = 0; i < hm->numBuckets; i++)
    {
        if (hm->keyBuckets[i] == NULL)
            printf("%d:\tEMPTY\n", i);
        else
            printf("%d:\t%s : %d\n", i, hm->keyBuckets[i], hm->valueBuckets[i]);
    }
    printf("\n");
}

void getValue(HashMap* hm, char* key, int* value)
{
    int index = hashFunction(hm, key);

    if (hm->keyBuckets[index] == NULL ||
        strcmp(hm->keyBuckets[index], key) != 0)
    {
        printf("The key '%s' does not exist\n\n", key);
    }
    else
    {
        *value = hm->valueBuckets[index];
        printf("The key '%s' has the value '%d'\n\n", key, *value);
    }
}

void deleteKey(HashMap* hm, char* key)
{
    int index = hashFunction(hm, key);

    if (hm->keyBuckets[index] == NULL ||
        strcmp(hm->keyBuckets[index], key) != 0)
    {
        printf("The key '%s' does not exist\n\n", key);
    }
    else
        hm->keyBuckets[index] = NULL;
}

int main(void)
{
    HashMap hm;
    initHashMap(&hm, INITIAL_SIZE);

    insert(&hm, "abc", 50);
    insert(&hm, "def", 100);

    print(&hm);

    char* key = "abc";
    int value = 0;
    getValue(&hm, key, &value);

    key = "xyz";
    value = 0;
    getValue(&hm, key, &value);
    
    key = "abc";
    deleteKey(&hm, key);
    
    printf("After deleting the key '%s':\n", key);
    print(&hm);

    return 0;
}