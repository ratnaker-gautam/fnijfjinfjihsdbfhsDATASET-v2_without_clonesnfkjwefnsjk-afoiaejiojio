//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void reverse_string(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

void capitalize_string(char *str) {
    int i = 0;

    while (str[i]!= '\0') {
        str[i] = toupper(str[i]);
        i++;
    }
}

void remove_whitespace(char *str) {
    int i = 0;
    int j = 0;

    while (str[i]!= '\0') {
        if (!isspace(str[i])) {
            str[j] = str[i];
            j++;
        }
        i++;
    }

    str[j] = '\0';
}

int main() {
    char input_string[MAX_LENGTH];

    // Get input string from user
    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    // Remove newline character from input string
    input_string[strcspn(input_string, "\n")] = '\0';

    // Reverse the input string
    reverse_string(input_string);

    // Capitalize the input string
    capitalize_string(input_string);

    // Remove whitespace from the input string
    remove_whitespace(input_string);

    // Print the modified string
    printf("Modified string: %s\n", input_string);

    return 0;
}