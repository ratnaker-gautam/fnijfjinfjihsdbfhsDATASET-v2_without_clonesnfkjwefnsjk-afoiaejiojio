//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: active
#include <stdio.h>
#include <string.h>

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
    if (str[0] == 'a' || str[0] == 'A') {
        str[0] = str[0] - 'a';
        str[0] = str[0] + 'A';
    }
}

// Function to remove duplicates from a string
void remove_dupes(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = 1; i < strlen(str); i++) {
        if (str[i] != str[j - 1]) {
            str[j] = str[i];
            j++;
        }
    }
    str[j] = '\0';
}

int main() {
    char str[50];

    // Get input from user
    printf("Enter a string: ");
    fgets(str, 50, stdin);

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Capitalize the first letter
    capitalize_first(str);
    printf("Capitalized string: %s\n", str);

    // Remove duplicates
    remove_dupes(str);
    printf("String without duplicates: %s\n", str);

    return 0;
}