#include <stdio.h>
#include <string.h>
#include "hashMap.h"

// User supplied functions for printing/hashing/copying/comparing certain key/value data types
// ------------------------------------------------------------------
void print_string_int(const void* key, const void* value)
{
    printf("%s : %d\n", (const char*)key, *(const int*)value);
}

void print_string_string(const void* key, const void* value)
{
    printf("%s : %s\n", (const char*)key, (const char*)value);
}

size_t hash_func_string(const void* key)
{
    size_t i = 0;
    size_t total = 0;

    while (((char*)key)[i] != '\0')
        total += (unsigned char)((char*)key)[i++]; // char may be signed, so characters like 'é' would be negative and make total (size_t) wrap

    return total;
}

void* copy_string(const void* strKey)
{
    return(strdup(strKey));
}

// If two string keys are equal, true is returned
bool string_keys_equal(const void* keyA, const void* keyB)
{
    return (strcmp((const char*)keyA, (const char*)keyB) == 0);
}

void debug_insert(HashMap* hm, const void* key, const void* value)
{
    InsertState state = insert(hm, key, value);
    const char* message = "NORMAL INSERTION";
    switch(state)
    {
        case NORMAL_INSERT:
            break;
        case KEY_EXISTS:
            message = "KEY EXISTS";
            break;
        case COLLISION:
            message = "COLLISION";
            break;
        case REHASH:
            message = "REHASH";
            break;
        default:
            message = "UNKNOWN";
            break;
    }
    printf("Inserting... %s\n", message);
}
// ------------------------------------------------------------------

int main(void)
{
    HashMap hm;
    if(!initHashMap(&hm, INITIAL_CAPACITY, sizeof(char*), sizeof(int),
                print_string_int, hash_func_string,
                copy_string, NULL, string_keys_equal))
    {
        fprintf(stderr, "initHashMap() failed\n");
        return EXIT_FAILURE;
    }
            

    HashMap hm2;
    if(!initHashMap(&hm2, INITIAL_CAPACITY, sizeof(char*), sizeof(char*),
                print_string_string, hash_func_string,
                copy_string, copy_string, string_keys_equal))
    {
        fprintf(stderr, "initHashMap() failed\n");
        return EXIT_FAILURE;
    }

    // Insert manually
    // insert(&hm, "abc", 50);
    // insert(&hm, "def", 100);

    // Insert into a "string : int" hash map
    char buf[32];
    for (int i = 0; i < 2; i++)
    {
        scanf("%31s", buf);
        debug_insert(&hm, buf, &i);
    }

    print(&hm);

    // Insert into a "string : string" hash map
    char* values[2] = {"this is a string", "another string"};
    for (int i = 0; i < 2; i++)
    {
        scanf("%31s", buf);
        debug_insert(&hm2, buf, values[i]);
    }

    print(&hm2);

    char* key = "abc";
    void* value = NULL;

    // Search for a key and retrieve its value (int)
    if (getValue(&hm, key, &value))
        printf("The key '%s' has the value '%d'\n\n", key, *(int*)value);
    else
        printf("The key '%s' was not found\n\n", key); 

    value = NULL;

    // Use the same function to retrieve a string value
    if (getValue(&hm2, key, &value))
        printf("The key '%s' has the value '%s'\n\n", key, (char*)value);
    else
       printf("The key '%s' was not found\n\n", key);  

    // Key not found example
    key = "X";
    value = NULL;
    if (getValue(&hm, key, &value))
        printf("The key '%s' has the value '%d'\n\n", key, *(int*)value);
    else
        printf("The key '%s' was not found\n\n", key);

    key = "abc";
    deleteKey(&hm, key);

    // Proof that "abc" was deleted
    print(&hm);

    // Key not found example
    key = "X";
    deleteKey(&hm, key);

    freeHashMap(&hm);
    freeHashMap(&hm2);

    return EXIT_SUCCESS;
}