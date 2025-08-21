//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    int length;
    int i, j;
    int count = 0;
    int num_vowels = 0;

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove leading and trailing whitespace
    input[strcspn(input, "\r\n")] = '\0';
    input[strcspn(input, "\n")] = '\0';

    // Get length of input string
    length = strlen(input);

    // Initialize output string
    strcpy(output, input);

    // Count number of vowels
    for (i = 0; i < length; i++) {
        if (isalpha(input[i])) {
            if (tolower(input[i]) == 'a' || tolower(input[i]) == 'e' || tolower(input[i]) == 'i' || tolower(input[i]) == 'o' || tolower(input[i]) == 'u') {
                num_vowels++;
            }
        }
    }

    // Reverse input string
    for (i = 0, j = length - 1; i < j; i++, j--) {
        char temp = input[i];
        input[i] = input[j];
        input[j] = temp;
    }

    // Remove all vowels
    for (i = 0; i < length; i++) {
        if (isalpha(input[i])) {
            if (tolower(input[i])!= 'a' && tolower(input[i])!= 'e' && tolower(input[i])!= 'i' && tolower(input[i])!= 'o' && tolower(input[i])!= 'u') {
                output[count++] = input[i];
            }
        }
    }

    // Convert output string to uppercase
    for (i = 0; i < count; i++) {
        output[i] = toupper(output[i]);
    }

    // Print results
    printf("Original string: %s\n", input);
    printf("Reversed string: %s\n", input);
    printf("Number of vowels: %d\n", num_vowels);
    printf("String without vowels: %s\n", output);

    return 0;
}