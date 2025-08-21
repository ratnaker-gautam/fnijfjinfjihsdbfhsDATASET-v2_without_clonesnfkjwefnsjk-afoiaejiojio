//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
    size_t length;
} String;

String* createString(const char *initial) {
    String *str = (String *) malloc(sizeof(String));
    if (!str) {
        fprintf(stderr, "Memory allocation failed for String struct.\n");
        exit(EXIT_FAILURE);
    }
    
    str->length = strlen(initial);
    str->data = (char *) malloc(str->length + 1); // +1 for null terminator
    if (!str->data) {
        fprintf(stderr, "Memory allocation failed for String data.\n");
        free(str);
        exit(EXIT_FAILURE);
    }
    
    strcpy(str->data, initial);
    return str;
}

void appendToString(String *str, const char *suffix) {
    size_t suffix_len = strlen(suffix);
    str->data = realloc(str->data, str->length + suffix_len + 1);  // reallocate
    if (!str->data) {
        fprintf(stderr, "Reallocation failed during string append.\n");
        free(str->data);
        free(str);
        exit(EXIT_FAILURE);
    }
    
    strcat(str->data, suffix);
    str->length += suffix_len; // update length
}

void printString(const String *str) {
    printf("String data: %s\n", str->data);
    printf("String length: %zu\n", str->length);
}

void freeString(String *str) {
    if (str) {
        free(str->data);
        free(str);
    }
}

void manipulateStrings() {
    const char *greeting = "Hello, ";
    const char *name = "World!";
    
    String *str = createString(greeting);
    appendToString(str, name);
    
    printString(str);
    
    freeString(str);
}

int main() {
    printf("Starting String Manipulation Program...\n");
    manipulateStrings();
    printf("Program completed successfully!\n");
    
    return 0;
}