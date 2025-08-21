//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: detailed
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
    if (str[0] == 'a' || str[0] == 'A') {
        str[0] = str[0] - 'a' + 'A';
    }
}

// Function to remove leading and trailing spaces from a string
void remove_spaces(char *str) {
    char *ptr = str;
    while (*ptr == ' ' || *ptr == '\t') {
        ptr++;
    }
    strcpy(str, ptr);
    ptr = str + strlen(str) - 1;
    while (*ptr == ' ' || *ptr == '\t') {
        ptr--;
    }
    *ptr = '\0';
}

int main() {
    char str[] = "hello   world";
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    capitalize_first_letter(str);
    printf("Capitalized string: %s\n", str);

    remove_spaces(str);
    printf("String without spaces: %s\n", str);

    return 0;
}