//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: accurate
#include <stdio.h>
#include <string.h>

// Custom string manipulation functions

// Reverses a string in-place
void reverse_string(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Converts a string to uppercase
void to_uppercase(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] -= 32;
        }
    }
}

// Converts a string to lowercase
void to_lowercase(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] += 32;
        }
    }
}

// Removes all occurrences of a character from a string
void remove_char(char* str, char c) {
    int len = strlen(str);
    int i = 0;
    int j = 0;
    while (i < len) {
        if (str[i] != c) {
            str[j++] = str[i];
        }
        i++;
    }
    str[j] = '\0';
}

// Replaces all occurrences of a character with another character in a string
void replace_char(char* str, char old_char, char new_char) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] == old_char) {
            str[i] = new_char;
        }
    }
}

// Main program

int main() {
    // Create a string
    char str[] = "Hello, world!";

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Convert the string to uppercase
    to_uppercase(str);
    printf("Uppercase string: %s\n", str);

    // Convert the string to lowercase
    to_lowercase(str);
    printf("Lowercase string: %s\n", str);

    // Remove all occurrences of the character 'l' from the string
    remove_char(str, 'l');
    printf("String with 'l' removed: %s\n", str);

    // Replace all occurrences of the character 'o' with the character 'a' in the string
    replace_char(str, 'o', 'a');
    printf("String with 'o' replaced with 'a': %s\n", str);

    return 0;
}