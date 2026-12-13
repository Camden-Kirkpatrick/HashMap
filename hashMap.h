#pragma once
#include <stdlib.h>
#include <stdbool.h>

typedef struct
{
    size_t size;
    void** keys;
    void** values;
    size_t valueSize;

    void (*printFunc)(const void*, const void*);
    size_t (*hashFunc)(const void*);
} HashMap;

void initHashMap(HashMap* hm , size_t size, size_t valueSize, void (*printFunc)(const void*, const void*), size_t (*hashFunc)(const void*));

size_t hashFunction(HashMap* hm, const void* key);

void insert(HashMap* hm, const void* key, const void* value);

void print(HashMap* hm);

void deleteKey(HashMap* hm, const void* key);

bool getValue(HashMap* hm, const void* key, void** value);