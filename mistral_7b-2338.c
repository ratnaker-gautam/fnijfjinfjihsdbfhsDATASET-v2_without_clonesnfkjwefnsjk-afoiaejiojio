//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <alloca.h>
#include <assert.h>

#define MAX_LEN 100

void safe_strcat(char* dest, const char* src, size_t size) {
    size_t dest_len = strlen(dest);
    size_t src_len = strlen(src);

    if (dest_len + src_len >= size) {
        fprintf(stderr, "Destination string is not large enough.\n");
        exit(EXIT_FAILURE);
    }

    strcat(dest, src);
}

void safe_strcpy(char* dest, const char* src, size_t size) {
    size_t src_len = strlen(src);

    if (src_len >= size) {
        fprintf(stderr, "Source string is larger than the destination.\n");
        exit(EXIT_FAILURE);
    }

    strncpy(dest, src, size);
    dest[size - 1] = '\0';
}

void safe_strcat_alloc(char** dest, const char* src, size_t* size) {
    size_t dest_len = strlen(*dest);
    size_t src_len = strlen(src);

    if (*size <= dest_len + src_len) {
        size_t new_size = (*size) * 2;

        while (*size <= dest_len + src_len) {
            new_size *= 2;
        }

        *dest = realloc(*dest, new_size + 1);
        if (*dest == NULL) {
            fprintf(stderr, "Failed to reallocate memory.\n");
            exit(EXIT_FAILURE);
        }
    }

    strcat(*dest, src);
    (*size) += strlen(src) + 1;
}

int main(void) {
    char str1[MAX_LEN] = "";
    char str2[MAX_LEN] = "Hello";
    char* str3 = NULL;
    size_t str3_size = 0;

    safe_strcpy(str1, "World", MAX_LEN);
    safe_strcat(str1, str2, MAX_LEN);

    safe_strcpy(str2, "!", 1);
    safe_strcat_alloc(&str3, str1, &str3_size);

    printf("str1: %s\n", str1);
    printf("str2: %s\n", str2);
    printf("str3: %s\n", str3);

    free(str3);

    return EXIT_SUCCESS;
}