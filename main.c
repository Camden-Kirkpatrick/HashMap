#include <stdio.h>
#include <stdlib.h>

#define INITIAL_SIZE 5

typedef struct
{
    size_t numBuckets;
    char* keyBuckets;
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

int hashFunction(HashMap* hm, char key)
{
    return (int)key % hm->numBuckets;
}

void insert(HashMap* hm, char key, int value)
{
    int index = hashFunction(hm, key);

    hm->keyBuckets[index] = key;
    hm->valueBuckets[index] = value;
}

void print(HashMap* hm)
{
    for (int i = 0; i < hm->numBuckets; i++)
    {
        if (hm->keyBuckets[i] == '\0')
            printf("%d:\tEMPTY\n", i);
        else
            printf("%d:\t%c -> %d\n", i, hm->keyBuckets[i], hm->valueBuckets[i]);
    }
    printf("\n");
}

int main(void)
{
    HashMap hm;
    initHashMap(&hm, INITIAL_SIZE);

    insert(&hm, 'a', 5);
    insert(&hm, 'b', 6);

    print(&hm);

    return 0;
}