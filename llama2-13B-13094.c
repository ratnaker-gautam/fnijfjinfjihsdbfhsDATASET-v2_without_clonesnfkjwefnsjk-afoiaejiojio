//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: complete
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
void capitalize_first_letter(char *str) {
    if (strlen(str) > 0) {
        str[0] = toupper(str[0]);
    }
}

// Function to replace all occurrences of a substring in a string
void replace_substring(char *str, char *find, char *replace) {
    int i, j;

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (strcmp(str + i, find) == 0) {
            str[j] = replace[0];
            j++;
            i++;
        }
    }
}

int main() {
    char str[] = "hello world";
    char upper_str[] = "HELLO WORLD";
    char replaced_str[] = "hello Bob";

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Capitalize the first letter of the string
    capitalize_first_letter(str);
    printf("Capitalized string: %s\n", str);

    // Replace all occurrences of "world" with "Bob"
    replace_substring(str, "world", replaced_str);
    printf("Replaced string: %s\n", str);

    return 0;
}