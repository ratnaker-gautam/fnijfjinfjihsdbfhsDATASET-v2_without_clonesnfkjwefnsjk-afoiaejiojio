//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Introspective text processing example

// Function to introspectively find and replace a substring
char *find_and_replace(char *str, char *target, char *replacement) {
    if (strlen(target) == 0) {
        printf("Target string cannot be empty.\n");
        return str;
    }
    int target_len = strlen(target);
    int replacement_len = strlen(replacement);
    int str_len = strlen(str);
    char *result = malloc(str_len + replacement_len - target_len + 1);
    if (result == NULL) {
        printf("Error allocating memory for result string.\n");
        return str;
    }
    int i = 0;
    int j = 0;
    int found = 0;
    while (i < str_len) {
        if (str[i] == target[j]) {
            j++;
            if (j == target_len) {
                found = 1;
                for (int k = 0; k < replacement_len; k++) {
                    result[i + k] = replacement[k];
                }
                i += replacement_len;
                j = 0;
            }
        } else {
            result[i] = str[i];
            i++;
            j = 0;
        }
    }
    if (!found) {
        printf("Target string not found in input string.\n");
        free(result);
        return str;
    }
    result[i] = '\0';
    return result;
}

int main() {
    // Introspective text processing
    char *str = "Hello, world! This is a test.";
    // Introspectively find and replace the word "test" with "example."
    char *target = "test";
    char *replacement = "example";
    char *result = find_and_replace(str, target, replacement);
    // Print the result
    printf("%s\n", result);
    // Free the allocated memory
    free(result);
    return 0;
}