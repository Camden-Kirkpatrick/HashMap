#pragma once

typedef struct
{
    size_t size;
    char** keys;
    void** values;

    void (*printFunc)(const void*, const void*);
} HashMap;