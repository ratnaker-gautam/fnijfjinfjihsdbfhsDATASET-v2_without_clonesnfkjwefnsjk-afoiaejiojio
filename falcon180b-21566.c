//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000 // Maximum length of a string

int main() {
    char input_string[MAX_LENGTH]; // Input string
    char output_string[MAX_LENGTH]; // Output string
    int i, j, k, n;

    // Prompt user for input string
    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    // Remove leading and trailing white spaces
    j = 0;
    for (i = 0; input_string[i]!= '\0'; i++) {
        if (!isspace(input_string[i])) {
            input_string[j++] = input_string[i];
        }
    }
    input_string[j] = '\0';

    // Reverse the input string
    for (i = strlen(input_string) - 1, j = 0; i >= 0; i--, j++) {
        output_string[j] = input_string[i];
    }
    output_string[j] = '\0';

    // Capitalize the first letter of each word
    k = 0;
    for (i = 0; output_string[i]!= '\0'; i++) {
        if (isspace(output_string[i])) {
            output_string[i] = toupper(output_string[i]);
            k = i + 1;
        } else if (k > 0) {
            output_string[i] = tolower(output_string[i]);
        }
    }

    // Count the number of words in the input string
    n = 1; // Assume there is at least one word
    for (i = 0; input_string[i]!= '\0'; i++) {
        if (isspace(input_string[i])) {
            n++;
        }
    }

    // Print the reversed and capitalized string, along with the number of words
    printf("Reversed and capitalized string: %s\n", output_string);
    printf("Number of words: %d\n", n);

    return 0;
}