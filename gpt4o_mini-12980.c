//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 256
#define TOKEN_DELIMITERS " ,.;:-\n"

void safe_str_copy(char *dest, const char *src, size_t dest_size) {
    if (strlen(src) >= dest_size) {
        fprintf(stderr, "Error: source string is too long for destination buffer.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(dest, src, dest_size - 1);
    dest[dest_size - 1] = '\0'; // Ensure null termination
}

void concatenate_strings(const char *str1, const char *str2, char *result, size_t result_size) {
    if (strlen(str1) + strlen(str2) >= result_size) {
        fprintf(stderr, "Error: concatenated string is too long for result buffer.\n");
        exit(EXIT_FAILURE);
    }
    snprintf(result, result_size, "%s%s", str1, str2);
}

int find_substring(const char *haystack, const char *needle) {
    char *pos = strstr(haystack, needle);
    return (pos != NULL) ? (int)(pos - haystack) : -1; // return index or -1
}

void tokenize_string(const char *str) {
    char *str_copy = malloc(strlen(str) + 1);
    if (!str_copy) {
        fprintf(stderr, "Error: memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    safe_str_copy(str_copy, str, strlen(str) + 1);

    char *token = strtok(str_copy, TOKEN_DELIMITERS);
    printf("Tokens:\n");
    while (token != NULL) {
        printf(" - %s\n", token);
        token = strtok(NULL, TOKEN_DELIMITERS);
    }
    free(str_copy);
}

int main() {
    char str1[MAX_STRING_LENGTH];
    char str2[MAX_STRING_LENGTH];
    char concatenated_result[2 * MAX_STRING_LENGTH];

    printf("Enter first string: ");
    if (!fgets(str1, sizeof(str1), stdin)) {
        fprintf(stderr, "Error: reading input failed.\n");
        return EXIT_FAILURE;
    }
    str1[strcspn(str1, "\n")] = '\0'; // Remove newline character

    printf("Enter second string: ");
    if (!fgets(str2, sizeof(str2), stdin)) {
        fprintf(stderr, "Error: reading input failed.\n");
        return EXIT_FAILURE;
    }
    str2[strcspn(str2, "\n")] = '\0'; // Remove newline character

    // Concatenate strings
    concatenate_strings(str1, str2, concatenated_result, sizeof(concatenated_result));
    printf("Concatenated result: %s\n", concatenated_result);

    // Search substring
    char search_term[MAX_STRING_LENGTH];
    printf("Enter a substring to search for: ");
    if (!fgets(search_term, sizeof(search_term), stdin)) {
        fprintf(stderr, "Error: reading input failed.\n");
        return EXIT_FAILURE;
    }
    search_term[strcspn(search_term, "\n")] = '\0'; // Remove newline character

    int index = find_substring(concatenated_result, search_term);
    if (index != -1) {
        printf("Substring '%s' found at index %d.\n", search_term, index);
    } else {
        printf("Substring '%s' not found.\n", search_term);
    }

    // Tokenize concatenated string
    tokenize_string(concatenated_result);

    return 0;
}