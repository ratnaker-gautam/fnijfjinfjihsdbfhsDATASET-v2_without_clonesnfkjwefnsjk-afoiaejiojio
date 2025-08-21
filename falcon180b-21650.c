//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Function prototypes
void *safe_malloc(size_t size);
int safe_strcmp(const char *s1, const char *s2);
void safe_exit(int status);

// Global variables
bool error_occurred = false;
char error_message[256] = "";

int main() {
    char input_string[256];
    printf("Enter a string: ");
    fgets(input_string, sizeof(input_string), stdin);

    if (safe_strcmp(input_string, "hello world")!= 0) {
        snprintf(error_message, sizeof(error_message), "Invalid input: %s", input_string);
        error_occurred = true;
    }

    if (error_occurred) {
        safe_exit(1);
    } else {
        safe_exit(0);
    }

    return 0;
}

void *safe_malloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        snprintf(error_message, sizeof(error_message), "Memory allocation error: %zu bytes", size);
        error_occurred = true;
        return NULL;
    }
    return ptr;
}

int safe_strcmp(const char *s1, const char *s2) {
    int result = strcmp(s1, s2);
    if (result!= 0) {
        snprintf(error_message, sizeof(error_message), "String comparison error: \"%s\"!= \"%s\"", s1, s2);
        error_occurred = true;
    }
    return result;
}

void safe_exit(int status) {
    if (error_occurred) {
        fprintf(stderr, "%s\n", error_message);
    }
    exit(status);
}