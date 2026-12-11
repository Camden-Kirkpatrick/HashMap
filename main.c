#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashMap.h"

#define INITIAL_SIZE 10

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
    initHashMap(&hm, INITIAL_SIZE, sizeof(int), print_string_int);

    // HashMap hm2;
    // initHashMap(&hm2, INITIAL_SIZE, print_string_string);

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

    char* key = "abc";
    void* value = NULL;

    if (getValue(&hm, key, &value) == NOT_FOUND)
        printf("The key '%s' was not found\n", key);
    else
        printf("The key '%s' has the value '%d'\n", key, *(int*)value);

    // key = "xyz";
    // value = 0;
    // getValue(&hm, key, &value);
    
    // key = "abc";
    // deleteKey(&hm, key);
    
    print(&hm);

    for (size_t i = 0; i < hm.size; i++)
    {
        free(hm.keys[i]);
        free(hm.values[i]);
    }
    free(hm.keys);
    free(hm.values);
    hm.keys = NULL;
    hm.values = NULL;

    return 0;
}