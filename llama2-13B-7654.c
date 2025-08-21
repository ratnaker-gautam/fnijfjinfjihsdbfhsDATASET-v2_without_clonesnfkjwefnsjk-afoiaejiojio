//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1024

// Function to print a happy face
void print_happy_face() {
    printf(":)");
}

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

// Function to capitalize a string
void capitalize_string(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - 'a' + 'A';
        }
    }
}

int main() {
    char str[] = "Hello, World!";
    char *p = str;

    // Print a happy face
    print_happy_face();

    // Reverse the string
    reverse_string(p);

    // Print the reversed string
    printf("%s\n", p);

    // Capitalize the string
    capitalize_string(p);

    // Print the capitalized string
    printf("%s\n", p);

    return 0;
}