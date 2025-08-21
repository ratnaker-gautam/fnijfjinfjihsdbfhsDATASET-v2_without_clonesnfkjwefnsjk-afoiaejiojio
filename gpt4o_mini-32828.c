//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a dynamically allocated string
typedef struct {
    char *data;
} DynamicString;

// Function declarations
DynamicString* create_dynamic_string(const char *initial_data);
void destroy_dynamic_string(DynamicString *str);
void append_to_dynamic_string(DynamicString *str, const char *new_data);
void print_dynamic_string(const DynamicString *str);

int main() {
    // Create a dynamic string with initial value
    DynamicString *myString = create_dynamic_string("Hello, ");
    
    // Print the initial string
    print_dynamic_string(myString);
    
    // Append more data to the dynamic string
    append_to_dynamic_string(myString, "World!");
    print_dynamic_string(myString);
    
    // Cleanup
    destroy_dynamic_string(myString);
    
    return 0;
}

// Function to create a dynamic string and allocate memory
DynamicString* create_dynamic_string(const char *initial_data) {
    DynamicString *str = (DynamicString*)malloc(sizeof(DynamicString));
    if(str == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    str->data = (char*)malloc(strlen(initial_data) + 1);
    if(str->data == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        free(str);
        exit(EXIT_FAILURE);
    }
    strcpy(str->data, initial_data);
    return str;
}

// Function to append new data to the dynamic string
void append_to_dynamic_string(DynamicString *str, const char *new_data) {
    size_t current_length = strlen(str->data);
    size_t new_length = current_length + strlen(new_data);
    
    // Reallocate memory to accommodate the new data
    char *temp = (char*)realloc(str->data, new_length + 1);
    if(temp == NULL) {
        fprintf(stderr, "Memory reallocation failed!\n");
        destroy_dynamic_string(str);
        exit(EXIT_FAILURE);
    }
    
    str->data = temp;
    strcat(str->data, new_data);
}

// Function to print the dynamic string
void print_dynamic_string(const DynamicString *str) {
    printf("%s", str->data);
}

// Function to free the resources used by the dynamic string
void destroy_dynamic_string(DynamicString *str) {
    if(str != NULL) {
        free(str->data);
        free(str);
    }
}