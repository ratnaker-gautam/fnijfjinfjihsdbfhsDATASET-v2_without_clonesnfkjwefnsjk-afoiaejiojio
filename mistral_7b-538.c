//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 1024
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

void print_error_and_exit(const char* message) {
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}

bool is_alphanumeric(char c) {
    return isalnum(c);
}

size_t safe_strcpy(char* dest, size_t size, const char* src) {
    size_t src_len = strlen(src);

    if (src_len >= size) {
        print_error_and_exit("Source string too long for destination buffer.\n");
    }

    memcpy(dest, src, src_len + 1);
    dest[src_len] = '\0';

    return src_len + 1;
}

size_t safe_strncpy(char* dest, size_t size, const char* src, size_t n) {
    size_t src_len = strlen(src);

    if (src_len >= size) {
        print_error_and_exit("Source string too long for destination buffer.\n");
    }

    if (n < src_len + 1) {
        print_error_and_exit("Destination buffer size too small.\n");
    }

    memcpy(dest, src, src_len + 1);
    dest[src_len] = '\0';

    return src_len + 1;
}

size_t safe_strcat(char* dest, size_t size, const char* src) {
    size_t dest_len = strlen(dest);
    size_t src_len = strlen(src);

    if (dest_len + src_len >= size) {
        print_error_and_exit("Destination string too small.\n");
    }

    strcat(dest, src);

    return dest_len + src_len + 1;
}

int main() {
    char str1[MAX_STRING_LENGTH] = "";
    char str2[MAX_STRING_LENGTH] = "";
    char str3[MAX_STRING_LENGTH] = "";

    printf("Enter the first string: ");
    fgets(str1, MAX_STRING_LENGTH, stdin);

    printf("Enter the second string: ");
    fgets(str2, MAX_STRING_LENGTH, stdin);

    size_t str1_len = strlen(str1);
    size_t str2_len = strlen(str2);

    if (str1_len > str2_len) {
        safe_strncpy(str3, MAX_STRING_LENGTH, str2, str2_len);
        safe_strcat(str3, MAX_STRING_LENGTH, str1);
    } else {
        safe_strncpy(str3, MAX_STRING_LENGTH, str1, str1_len);
        safe_strcat(str3, MAX_STRING_LENGTH, str2);
    }

    printf("Combined string: %s\n", str3);

    return EXIT_SUCCESS;
}