#pragma once
#include <stdlib.h>
#include <stdbool.h>

#define INITIAL_CAPACITY 10

typedef enum
{
    EMPTY,
    FULL,
    DELETED = -1
} BucketState;

typedef struct
{
    size_t capacity;
    size_t size;
    void** keys;
    size_t keySize; // size in bytes of each key
    void** values;
    size_t valueSize; // size in bytes of each value
    BucketState* bucketStates; // EMPTY, FULL, OR DELETED

    // Function pointers that decide how the hash map will function
    void (*printFunc)(const void*, const void*);
    size_t (*hashFunc)(const void*);
    void* (*copyKeyFunc)(const void*);
    void* (*copyValueFunc)(const void*);
    bool (*compKeyFunc)(const void*, const void*);
} HashMap;

typedef enum
{
    NORMAL_INSERT,
    KEY_EXISTS,
    COLLISION,
    REHASH
} InsertState;

bool initHashMap(HashMap* hm , size_t capacity, size_t keySize, size_t valueSize,
                 void (*printFunc)(const void*, const void*),
                 size_t (*hashFunc)(const void*),
                 void* (*copyKeyFunc)(const void*),
                 void* (*copyValueFunc)(const void*),
                 bool (*compKeyFunc)(const void*, const void*)
                );

size_t hashFunction(HashMap* hm, const void* key);

void rehash(HashMap* hm);

InsertState insert(HashMap* hm, const void* key, const void* value);

void print(HashMap* hm);

bool getValue(HashMap* hm, const void* key, void** value);

bool deleteKey(HashMap* hm, const void* key);

void freeHashMap(HashMap* hm);