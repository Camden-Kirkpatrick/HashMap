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

int main(void)
{
    HashMap hm;
    initHashMap(&hm, INITIAL_SIZE);

    return 0;
}