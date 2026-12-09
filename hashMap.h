#pragma once
#include <stdlib.h>

typedef struct
{
    size_t size;
    char** keys;
    void** values;

    void (*printFunc)(const void*, const void*);
} HashMap;

void initHashMap(HashMap* hm , size_t size, void (*printFunc)(const void*, const void*));

int hashFunction(HashMap* hm, const char* key);

void insert(HashMap* hm, char* key, void* value);

void print(HashMap* hm);

void deleteKey(HashMap* hm, char* key);

// void getValue(HashMap* hm, char* key, int* value);