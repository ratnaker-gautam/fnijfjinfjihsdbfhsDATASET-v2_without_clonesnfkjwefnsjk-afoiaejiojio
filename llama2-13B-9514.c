//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to capitalize the first letter of a string
void capitalize_first(char *str) {
    if (str[0] == ' ') {
        str[0] = toupper(str[0]);
    }
}

// Function to remove leading and trailing spaces from a string
void trim_spaces(char *str) {
    int i, j;

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '\t') {
            str[j] = str[i];
            j++;
        }
    }
    str[j] = '\0';
}

// Function to replace all occurrences of a substring in a string
void replace_substr(char *str, char *old_sub, char *new_sub) {
    int i, j;

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (str[i] == old_sub[0]) {
            str[j] = new_sub[0];
            j++;
            i++;
            while (str[i] == old_sub[0]) {
                str[j] = new_sub[0];
                j++;
                i++;
            }
        } else {
            str[j] = str[i];
        }
    }
    str[j] = '\0';
}

int main() {
    char str[] = "   Hello World   ";

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Capitalize the first letter of the string
    capitalize_first(str);
    printf("Capitalized string: %s\n", str);

    // Remove leading and trailing spaces from the string
    trim_spaces(str);
    printf("Trimmed string: %s\n", str);

    // Replace all occurrences of "World" with "Universe"
    replace_substr(str, "World", "Universe");
    printf("Modified string: %s\n", str);

    return 0;
}