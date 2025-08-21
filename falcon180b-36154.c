//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int main() {
    char input_string[MAX_LENGTH];
    char output_string[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    // Remove leading and trailing white spaces
    input_string[strcspn(input_string, "\n")] = '\0';
    input_string[strspn(input_string, " ")] = '\0';

    // Convert the string to uppercase
    strcpy(output_string, input_string);
    for (int i = 0; i < strlen(output_string); i++) {
        output_string[i] = toupper(output_string[i]);
    }

    // Reverse the string
    char reversed_string[MAX_LENGTH];
    strcpy(reversed_string, output_string);
    int length = strlen(reversed_string);
    for (int i = 0; i < length / 2; i++) {
        char temp = reversed_string[i];
        reversed_string[i] = reversed_string[length - i - 1];
        reversed_string[length - i - 1] = temp;
    }

    // Count the number of vowels in the string
    int vowel_count = 0;
    for (int i = 0; i < strlen(reversed_string); i++) {
        if (reversed_string[i] == 'A' || reversed_string[i] == 'E' || reversed_string[i] == 'I' || reversed_string[i] == 'O' || reversed_string[i] == 'U' || reversed_string[i] == 'a' || reversed_string[i] == 'e' || reversed_string[i] == 'i' || reversed_string[i] == 'o' || reversed_string[i] == 'u') {
            vowel_count++;
        }
    }

    // Print the results
    printf("Original string: %s\n", input_string);
    printf("Uppercase string: %s\n", output_string);
    printf("Reversed string: %s\n", reversed_string);
    printf("Number of vowels: %d\n", vowel_count);

    return 0;
}