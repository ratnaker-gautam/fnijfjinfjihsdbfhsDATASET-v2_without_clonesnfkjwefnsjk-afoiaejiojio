//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: dynamic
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
    if (str[0] >= 'a' && str[0] <= 'z') {
        str[0] = str[0] - 'a' + 'A';
    }
}

// Function to remove duplicates from a string
void remove_duplicates(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = 1; i < strlen(str); i++, j++) {
        if (str[i] != str[j - 1]) {
            str[j] = str[i];
            j++;
        }
    }
    str[j] = '\0';
}

// Function to insert a string into another string
void insert_string(char *dest, char *src) {
    int i, j;

    for (i = 0, j = 0; i < strlen(dest); i++) {
        if (dest[i] == ' ') {
            dest[j] = src[j];
            j++;
        }
    }
    dest[j] = '\0';
}

int main() {
    char str1[] = "hello world";
    char str2[] = " this is a test";
    char str3[100];

    // Reverse the string
    reverse_string(str1);
    printf("Reversed string: %s\n", str1);

    // Capitalize the first letter
    capitalize_first_letter(str2);
    printf("Capitalized string: %s\n", str2);

    // Remove duplicates
    remove_duplicates(str3);
    printf("Duplicate-free string: %s\n", str3);

    // Insert a string into another string
    insert_string(str1, str2);
    printf("Inserted string: %s\n", str1);

    return 0;
}