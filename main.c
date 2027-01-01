#include <stdio.h>
#include <string.h>
#include "hashMap.h"

// User supplied functions for printing/hashing/copying/comparing certain key/value data types
// ------------------------------------------------------------------
void print_string_int(const void* key, const void* value)
{
    printf("key=\"%s\" : value=%d\n", (const char*)key, *(const int*)value);
}

void print_string_string(const void* key, const void* value)
{
    printf("key=\"%s\" : value=\"%s\"\n", (const char*)key, (const char*)value);
}

size_t hash_func_string(const void* key)
{
    size_t i = 0;
    size_t total = 0;
    const char* s = key;

    while (s[i] != '\0')
        total += (unsigned char)s[i++]; // char may be signed, so characters like 'é' would be negative and make total (size_t) wrap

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

const char* const insertMessages[4] = {
    [NORMAL_INSERT] = "NORMAL INSERT",
    [KEY_EXISTS] = "KEY EXISTS",
    [COLLISION] = "COLLISION",
    [REHASH] = "REHASH"
};

void debug_insert(HashMap* hm, const void* key, const void* value)
{
    InsertState state = insert(hm, key, value);
    const char* message = insertMessages[state];
    printf("Inserting... %s\n", message);
}
// ------------------------------------------------------------------

// Read and discard characters up to and including the next '\n' (or until EOF).
void clear_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

char* input_string(const size_t inputSize, const char* message)
{
    char* input = malloc(inputSize);

    printf("%s", message);
    if (fgets(input, inputSize, stdin) == NULL)
    {
        free(input);
        return NULL;
    }
    if (strchr(input, '\n') == NULL) // no '\n' -> the input is too big, so clear leftover input
        clear_line();
    input[strcspn(input, "\n")] = '\0';

    return input;
}

int* input_int(const char* message)
{
    int* input = malloc(sizeof(int));

    printf("%s", message);
    if (scanf("%d", input) != 1)
    {
        fprintf(stderr, "Failed to read user input\n");
        clear_line();
        free(input);
        return NULL;
    }
    clear_line();

    return input;
}

int main(void)
{
    HashMap hm1;
    if(!initHashMap(&hm1, INITIAL_CAPACITY, sizeof(char*), sizeof(int),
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

    HashMap* hashmaps[2] = {&hm1, &hm2};

    // Insert manually
    // insert(&hm, "abc", 50);
    // insert(&hm, "def", 100);

    void* inputKey;
    void* inputValue;
    char quit = ' ';
    int hmapIdx = 1;
    HashMap* hm = hashmaps[hmapIdx];

    while (quit != 'q')
    {
        if (!(inputKey = input_string(100, "Enter a key: ")))
            break;

        if (hmapIdx == 0)
        {
            if (!(inputValue = input_int("Enter a value: ")))
            {
                free(inputKey);
                continue;
            }
        }
        else
        {
            if (!(inputValue = input_string(100, "Enter a value: ")))
            {
                free(inputKey);
                break;
            }
        }

        debug_insert(hm, inputKey, inputValue);
        free(inputKey);
        free(inputValue);

        printf("To quit, press 'q': ");
        quit = getchar();
        if (quit != '\n')
            clear_line();
    }
    print(hm);
    printf("\n\n");

    return 0;

    // Insert into a "string : int" hash map
    // for (int i = 0; i < 2; i++)
    // {
    //     scanf("%31s", inputKey);
    //     debug_insert(&hm, inputKey, &i);
    // }
    //print(&hm);

    // Insert into a "string : string" hash map
    const char* values[2] = {"this is a string", "another string"};
    for (int i = 0; i < 2; i++)
    {
        scanf("%31s", inputKey);
        debug_insert(&hm2, inputKey, values[i]);
    }

    print(&hm2);

    const char* key = "abc";
    const void* value = NULL;

    // Search for a key and retrieve its value (int)
    if (getValue(&hm1, key, &value))
        printf("The key '%s' has the value '%d'\n\n", key, *(const int*)value);
    else
        printf("The key '%s' was not found\n\n", key); 

    value = NULL;

    // Use the same function to retrieve a string value
    if (getValue(&hm2, key, &value))
        printf("The key '%s' has the value '%s'\n\n", key, (const char*)value);
    else
       printf("The key '%s' was not found\n\n", key);  

    // Key not found example
    key = "X";
    value = NULL;
    if (getValue(&hm1, key, &value))
        printf("The key '%s' has the value '%d'\n\n", key, *(const int*)value);
    else
        printf("The key '%s' does not exist\n\n", key);

    key = "abc";
    if (deleteKey(&hm1, key))
        printf("The key '%s' was deleted\n\n", key);
    else
        printf("The key '%s' does not exist\n\n", key);

    // Proof that "abc" was deleted
    print(&hm1);

    // Key not found example
    key = "X";
    if (!deleteKey(&hm1, key))
        printf("Key '%s' does not exist\n\n", key);

    freeHashMap(&hm1);
    freeHashMap(&hm2);

    return EXIT_SUCCESS;
}