//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000 // Maximum length of string

int main() {
    char input[MAX_LENGTH]; // Input string
    char output[MAX_LENGTH]; // Output string
    int i, j, k; // Loop variables

    // Get input string from user
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove leading and trailing whitespaces
    for (i = 0, j = strlen(input) - 1; i < j; i++, j--) {
        if (!isspace(input[i]) &&!isspace(input[j])) {
            strncpy(output, input + i, j - i + 1);
            output[j - i + 1] = '\0';
            break;
        }
    }

    // Reverse the string
    for (i = strlen(output) - 1, j = 0; i >= j; i--, j++) {
        output[j] = output[i];
    }

    // Capitalize first letter of each word
    for (i = 0, j = 0; output[i]; i++) {
        if (isspace(output[i])) {
            output[i] = toupper(output[i]);
            j = i + 1;
        }
    }

    // Remove duplicate spaces
    for (i = 0, j = 0; output[i]; i++) {
        if (isspace(output[i])) {
            if (i > j) {
                output[j++] = output[i];
            }
        } else {
            output[j++] = output[i];
        }
    }
    output[j] = '\0';

    // Remove consecutive characters
    for (i = 0, j = 0; output[i]; i++) {
        if (i > j || output[i]!= output[j]) {
            output[j++] = output[i];
        }
    }
    output[j] = '\0';

    // Print output string
    printf("Output: %s\n", output);

    return 0;
}