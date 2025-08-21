//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STRLEN 1024

void string_manipulation(char *str) {
    // Step 1: Lowercase the string
    size_t len = strlen(str);
    char *new_str = malloc(len * sizeof(char));
    for (size_t i = 0; i < len; i++) {
        new_str[i] = tolower(str[i]);
    }
    str = new_str;

    // Step 2: Remove all whitespace characters
    for (size_t i = 0; i < len; i++) {
        if (!isspace(str[i])) {
            str[i] = toupper(str[i]);
        }
    }

    // Step 3: Replace all occurrences of "hello" with "hi"
    size_t hello_count = 0;
    for (size_t i = 0; i < len; i++) {
        if (strcmp(str + i, "hello") == 0) {
            hello_count++;
            str[i] = 'h';
            str[i + 3] = 'i';
        }
    }

    // Step 4: Reverse the string
    char *temp = str;
    str = malloc(len * sizeof(char));
    for (size_t i = 0; i < len; i++) {
        str[i] = temp[len - i - 1];
    }

    // Step 5: Print the modified string
    printf("%s\n", str);

    // Free memory
    free(new_str);
}

int main() {
    char str[] = "Hello World! How are you?";
    string_manipulation(str);
    return 0;
}