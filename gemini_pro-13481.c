//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Safe string concatenation function
char *str_concat(const char *s1, const char *s2) {
    size_t len1 = strlen(s1);
    size_t len2 = strlen(s2);

    char *result = malloc(len1 + len2 + 1);
    if (!result) {
        return NULL;
    }

    memcpy(result, s1, len1);
    memcpy(result + len1, s2, len2 + 1);

    return result;
}

// Safe string copy function
char *str_copy(const char *s) {
    size_t len = strlen(s);

    char *result = malloc(len + 1);
    if (!result) {
        return NULL;
    }

    memcpy(result, s, len + 1);

    return result;
}

// Safe string compare function
int str_cmp(const char *s1, const char *s2) {
    return strcmp(s1, s2);
}

// Safe string length function
size_t str_len(const char *s) {
    return strlen(s);
}

// Safe string search function
char *str_find(const char *s, const char *substring) {
    return strstr(s, substring);
}

// Safe string replace function
char *str_replace(const char *s, const char *substring, const char *replacement) {
    char *result = NULL;
    char *ptr = str_find(s, substring);

    if (ptr) {
        size_t len1 = ptr - s;
        size_t len2 = strlen(replacement);
        size_t len3 = strlen(s) - len1 - strlen(substring);

        result = malloc(len1 + len2 + len3 + 1);
        if (!result) {
            return NULL;
        }

        memcpy(result, s, len1);
        memcpy(result + len1, replacement, len2);
        memcpy(result + len1 + len2, ptr + strlen(substring), len3 + 1);
    }

    return result;
}

// Safe string split function
char **str_split(const char *s, const char *delimiter) {
    char **result = NULL;
    size_t count = 0;
    char *ptr = NULL;

    // Count the number of tokens
    ptr = str_find(s, delimiter);
    while (ptr) {
        count++;
        ptr = str_find(ptr + strlen(delimiter), delimiter);
    }

    // Allocate memory for the result
    result = malloc(sizeof(char *) * (count + 1));
    if (!result) {
        return NULL;
    }

    // Split the string into tokens
    ptr = s;
    for (int i = 0; i < count; i++) {
        ptr = str_find(ptr, delimiter);
        if (ptr) {
            size_t len = ptr - s;
            result[i] = malloc(len + 1);
            if (!result[i]) {
                for (int j = 0; j < i; j++) {
                    free(result[j]);
                }
                free(result);
                return NULL;
            }
            memcpy(result[i], s, len);
            result[i][len] = '\0';
            ptr += strlen(delimiter);
            s = ptr;
        }
    }

    // Add the last token
    result[count] = str_copy(s);

    return result;
}

// Safe string trim function
char *str_trim(const char *s) {
    size_t start = 0;
    size_t end = strlen(s) - 1;

    while (start < end && isspace(s[start])) {
        start++;
    }

    while (end > start && isspace(s[end])) {
        end--;
    }

    size_t len = end - start + 1;

    char *result = malloc(len + 1);
    if (!result) {
        return NULL;
    }

    memcpy(result, s + start, len);
    result[len] = '\0';

    return result;
}

int main() {
    // Example usage of the safe string manipulation functions

    char *s1 = "Hello";
    char *s2 = "World";

    char *s3 = str_concat(s1, s2);
    printf("%s\n", s3);  // Output: HelloWorld

    char *s4 = str_copy(s3);
    printf("%s\n", s4);  // Output: HelloWorld

    int cmp = str_cmp(s3, s4);
    printf("%d\n", cmp);  // Output: 0

    size_t len = str_len(s3);
    printf("%zu\n", len);  // Output: 10

    char *found = str_find(s3, "World");
    if (found) {
        printf("Found \"%s\" in \"%s\"\n", found, s3);  // Output: Found "World" in "HelloWorld"
    }

    char *replaced = str_replace(s3, "World", "Universe");
    printf("%s\n", replaced);  // Output: HelloUniverse

    char **split = str_split(s3, " ");
    for (int i = 0; split[i]; i++) {
        printf("%s\n", split[i]);  // Output: Hello World
    }

    char *trimmed = str_trim("   Hello World   ");
    printf("%s\n", trimmed);  // Output: Hello World

    // Free the allocated memory
    free(s3);
    free(s4);
    free(found);
    free(replaced);
    for (int i = 0; split[i]; i++) {
        free(split[i]);
    }
    free(split);
    free(trimmed);

    return 0;
}