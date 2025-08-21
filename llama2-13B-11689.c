//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 1024

// Function to reverse a string
void reverse_str(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to print a string in reverse
void print_rev(char *str) {
    int i;

    for (i = strlen(str) - 1; i >= 0; i--) {
        printf("%c", str[i]);
    }
}

// Function to capitalize the first letter of a string
void capitalize(char *str) {
    if (strlen(str) > 0) {
        str[0] = toupper(str[0]);
    }
}

// Function to print a string with alternating case
void print_alt(char *str) {
    int i;

    for (i = 0; i < strlen(str); i++) {
        if (i % 2 == 0) {
            printf("%c", str[i]);
        } else {
            printf("%c", toupper(str[i]));
        }
    }
}

int main() {
    char str[MAX_STR_LEN];
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Reverse the string
    reverse_str(str);

    // Print the string in reverse
    print_rev(str);

    // Capitalize the first letter of the string
    capitalize(str);

    // Print the string with alternating case
    print_alt(str);

    return 0;
}