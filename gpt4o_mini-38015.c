//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 256
#define INITIAL_CAPACITY 2

typedef struct {
    char **data;
    size_t size;
    size_t capacity;
} StringArray;

// Function prototypes
StringArray* create_string_array();
void add_string(StringArray *array, const char *string);
void free_string_array(StringArray *array);
void print_string_array(const StringArray *array);

// Main function demonstrating the usage of the StringArray
int main() {
    StringArray *array = create_string_array();
    if (!array) {
        fprintf(stderr, "Failed to create StringArray\n");
        return EXIT_FAILURE;
    }

    add_string(array, "Hello, World!");
    add_string(array, "Welcome to memory management in C.");
    add_string(array, "Linux is awesome!");
    add_string(array, "This is a dynamic array of strings.");
    add_string(array, "Goodbye!");

    print_string_array(array);
    free_string_array(array);
    
    return EXIT_SUCCESS;
}

// Create a new StringArray with initial capacity
StringArray* create_string_array() {
    StringArray *array = malloc(sizeof(StringArray));
    if (!array) {
        return NULL;
    }
    
    array->data = malloc(INITIAL_CAPACITY * sizeof(char*));
    if (!array->data) {
        free(array);
        return NULL;
    }
    
    array->size = 0;
    array->capacity = INITIAL_CAPACITY;
    return array;
}

// Add a string to the StringArray
void add_string(StringArray *array, const char *string) {
    if (array->size >= array->capacity) {
        // Resize the array
        array->capacity *= 2;
        char **new_data = realloc(array->data, array->capacity * sizeof(char*));
        if (!new_data) {
            fprintf(stderr, "Failed to resize StringArray\n");
            return;
        }
        array->data = new_data;
    }

    array->data[array->size] = malloc(strlen(string) + 1);
    if (array->data[array->size] == NULL) {
        fprintf(stderr, "Failed to allocate memory for string\n");
        return;
    }
    strcpy(array->data[array->size], string);
    array->size++;
}

// Free the memory allocated for the StringArray
void free_string_array(StringArray *array) {
    for (size_t i = 0; i < array->size; i++) {
        free(array->data[i]);
    }
    free(array->data);
    free(array);
}

// Print the contents of the StringArray
void print_string_array(const StringArray *array) {
    printf("StringArray contents:\n");
    for (size_t i = 0; i < array->size; i++) {
        printf("%zu: %s\n", i + 1, array->data[i]);
    }
}