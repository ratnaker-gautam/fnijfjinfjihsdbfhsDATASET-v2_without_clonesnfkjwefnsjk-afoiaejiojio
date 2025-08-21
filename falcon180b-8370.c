//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 1000

int main() {
    char input_string[MAX_STRING_LENGTH];
    printf("Enter a string: ");
    fgets(input_string, MAX_STRING_LENGTH, stdin);

    // Remove leading and trailing spaces
    input_string[strcspn(input_string, "\n")] = '\0';
    input_string[0] = toupper(input_string[0]);

    // Reverse the string
    char reversed_string[MAX_STRING_LENGTH];
    strcpy(reversed_string, input_string);
    int length = strlen(reversed_string);
    for (int i = 0; i < length / 2; i++) {
        char temp = reversed_string[i];
        reversed_string[i] = reversed_string[length - i - 1];
        reversed_string[length - i - 1] = temp;
    }

    // Count the number of vowels
    int vowel_count = 0;
    for (int i = 0; i < strlen(reversed_string); i++) {
        if (reversed_string[i] == 'A' || reversed_string[i] == 'E' ||
            reversed_string[i] == 'I' || reversed_string[i] == 'O' ||
            reversed_string[i] == 'U' || reversed_string[i] == 'a' ||
            reversed_string[i] == 'e' || reversed_string[i] == 'i' ||
            reversed_string[i] == 'o' || reversed_string[i] == 'u') {
            vowel_count++;
        }
    }

    // Remove all vowels from the string
    char vowels[] = "AEIOUaeiou";
    char vowel_removed_string[MAX_STRING_LENGTH];
    int j = 0;
    for (int i = 0; i < strlen(reversed_string); i++) {
        if (strchr(vowels, reversed_string[i]) == NULL) {
            vowel_removed_string[j++] = reversed_string[i];
        }
    }
    vowel_removed_string[j] = '\0';

    // Output the results
    printf("Reversed string: %s\n", reversed_string);
    printf("Number of vowels: %d\n", vowel_count);
    printf("String with vowels removed: %s\n", vowel_removed_string);

    return 0;
}