#pragma once
#include <stdlib.h>

typedef struct
{
    size_t size;
    char** keys;
    void** values;
    size_t valueSize;

    void (*printFunc)(const void*, const void*);
} HashMap;

enum
{
    FOUND,
    NOT_FOUND
};

void initHashMap(HashMap* hm , size_t size, size_t valueSize, void (*printFunc)(const void*, const void*));

size_t hashFunction(HashMap* hm, const char* key);

void insert(HashMap* hm, const char* key, const void* value);

void print(HashMap* hm);

void deleteKey(HashMap* hm, const char* key);

int getValue(HashMap* hm, char* key, void** value);