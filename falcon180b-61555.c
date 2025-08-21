//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    int i, j, len;
    int count = 0;
    int vowels_count = 0;
    int consonants_count = 0;

    // Prompt user to enter a string
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove leading and trailing whitespace
    len = strlen(input);
    for (i = 0; i < len; i++) {
        if (!isspace(input[i])) {
            input[count++] = input[i];
        }
    }
    input[count] = '\0';

    // Count vowels and consonants
    for (i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            if (tolower(input[i]) == 'a' || tolower(input[i]) == 'e' || tolower(input[i]) == 'i' || tolower(input[i]) == 'o' || tolower(input[i]) == 'u') {
                vowels_count++;
            } else {
                consonants_count++;
            }
        }
    }

    // Convert string to uppercase
    for (i = 0; i < strlen(input); i++) {
        output[i] = toupper(input[i]);
    }

    // Reverse string
    for (i = strlen(output) - 1, j = 0; i >= 0; i--, j++) {
        output[j] = output[i];
    }

    // Print results
    printf("Original string: %s\n", input);
    printf("String in uppercase: %s\n", output);
    printf("Number of vowels: %d\n", vowels_count);
    printf("Number of consonants: %d\n", consonants_count);

    return 0;
}