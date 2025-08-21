//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STR_LEN 1024

// Function to reverse a string
void reverse_str(char *str) {
    int i, j, temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to capitalize the first letter of a string
void capitalize_first_letter(char *str) {
    if (*str == '\0') {
        return;
    }

    char first_letter = tolower(*str);
    str[0] = toupper(first_letter);
    str[1] = first_letter;
}

// Function to remove duplicates from a string
void remove_dupes(char *str) {
    int i, j;

    for (i = 0, j = 1; i < strlen(str); i++) {
        if (str[i] == str[j]) {
            continue;
        }
        str[j] = str[i];
        j++;
    }

    str[j] = '\0';
}

int main() {
    char str[] = "Hello World! How are you?";

    // Reverse the string
    reverse_str(str);
    printf("Reversed string: %s\n", str);

    // Capitalize the first letter
    capitalize_first_letter(str);
    printf("Capitalized string: %s\n", str);

    // Remove duplicates
    remove_dupes(str);
    printf("String after removing duplicates: %s\n", str);

    return 0;
}