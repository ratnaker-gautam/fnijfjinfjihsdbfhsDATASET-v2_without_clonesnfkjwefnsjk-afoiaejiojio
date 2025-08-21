//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

void reverseString(char* str);
void removeWhitespace(char* str);
int countChars(char* str, char ch);

int main() {
    char input[MAX_SIZE];
    char temp[MAX_SIZE];
    char output[MAX_SIZE];

    printf("Enter a string: ");
    fgets(input, MAX_SIZE, stdin);

    // Remove whitespace from input string
    removeWhitespace(input);

    // Reverse the input string
    reverseString(input);

    // Count the number of vowels in the reversed string
    int vowelCount = countChars(input, 'a');

    // Convert the reversed string to uppercase
    for (int i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            input[i] = toupper(input[i]);
        }
    }

    // Remove all vowels from the reversed string
    removeChars(input, 'AEIOUAEIOU');

    // Copy the modified string to the output string
    strcpy(output, input);

    // Print the modified string
    printf("Modified string: %s\n", output);

    return 0;
}

void reverseString(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

void removeWhitespace(char* str) {
    int len = strlen(str);
    int i = 0;
    while (i < len) {
        if (!isspace(str[i])) {
            str[i] = str[i + 1];
            i++;
        } else {
            i++;
        }
    }
    str[i] = '\0';
}

int countChars(char* str, char ch) {
    int count = 0;
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] == ch) {
            count++;
        }
    }
    return count;
}

void removeChars(char* str, char ch) {
    int len = strlen(str);
    int i = 0;
    while (i < len) {
        if (str[i]!= ch) {
            str[i] = str[i + 1];
            i++;
        } else {
            i++;
        }
    }
    str[i] = '\0';
}