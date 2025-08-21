//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Assumes str is a valid C string.
// Returns the length of the string (excluding the null-terminator).
size_t strlen_introspective(const char *str) {
    size_t len = 0;
    while (*str++) {
        len++;
    }
    return len;
}

// Assumes str is a valid C string that is not empty.
// Returns a pointer to the end of the string (pointing to the null-terminator).
char *strndup_introspective(const char *str, size_t n) {
    if (n == 0) {
        return NULL;
    }

    char *new_str = malloc(n + 1);
    if (new_str == NULL) {
        return NULL;
    }

    memcpy(new_str, str, n);
    new_str[n] = '\0';

    return new_str;
}

// Assumes str1 and str2 are valid C strings.
// Returns a pointer to the first occurrence of str2 in str1, or NULL if not found.
char *strstr_introspective(const char *str1, const char *str2) {
    size_t len1 = strlen_introspective(str1);
    size_t len2 = strlen_introspective(str2);
    if (len2 > len1) {
        return NULL;
    }

    for (size_t i = 0; i <= len1 - len2; i++) {
        if (memcmp(str1 + i, str2, len2) == 0) {
            return (char *)str1 + i;
        }
    }

    return NULL;
}

// Assumes str is a valid C string.
// Reverses the order of the characters in the string.
void strrev_introspective(char *str) {
    size_t len = strlen_introspective(str);
    for (size_t i = 0; i < len / 2; i++) {
        char tmp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = tmp;
    }
}

int main() {
    char str[] = "Hello, world!";

    // Demonstrates the strlen_introspective function.
    size_t len = strlen_introspective(str);
    printf("The length of the string \"%s\" is %zu.\n", str, len);

    // Demonstrates the strndup_introspective function.
    char *new_str = strndup_introspective(str, len);
    printf("The new string is \"%s\".\n", new_str);
    free(new_str);

    // Demonstrates the strstr_introspective function.
    char *found = strstr_introspective(str, "world");
    if (found != NULL) {
        printf("The substring \"world\" was found at position %zu.\n", found - str);
    } else {
        printf("The substring \"world\" was not found.\n");
    }

    // Demonstrates the strrev_introspective function.
    strrev_introspective(str);
    printf("The reversed string is \"%s\".\n", str);

    return 0;
}