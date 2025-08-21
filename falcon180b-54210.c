//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 1000

int main() {
    char input_string[MAX_STRING_LENGTH] = {0};
    char output_string[MAX_STRING_LENGTH] = {0};
    int string_length = 0;
    int i, j;
    int count = 0;

    // Prompt the user for a string input
    printf("Enter a string: ");
    fgets(input_string, MAX_STRING_LENGTH, stdin);
    string_length = strlen(input_string);

    // Remove leading and trailing whitespaces
    for (i = 0; i < string_length; i++) {
        if (!isspace(input_string[i])) {
            input_string[count] = input_string[i];
            count++;
        }
    }
    input_string[count] = '\0';

    // Reverse the string
    for (i = strlen(input_string) - 1, j = 0; i >= 0; i--, j++) {
        output_string[j] = input_string[i];
    }
    output_string[j] = '\0';

    // Convert the string to uppercase
    for (i = 0; i < strlen(output_string); i++) {
        output_string[i] = toupper(output_string[i]);
    }

    // Convert the string to lowercase
    for (i = 0; i < strlen(output_string); i++) {
        output_string[i] = tolower(output_string[i]);
    }

    // Check if the string is a palindrome
    if (strcmp(output_string, input_string) == 0) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}