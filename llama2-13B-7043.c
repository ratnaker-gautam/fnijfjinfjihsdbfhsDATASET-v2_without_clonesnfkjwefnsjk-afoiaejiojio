//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: happy
#include <stdio.h>
#include <string.h>

#define MAX_STR_LEN 50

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

// Function to capitalize the first letter of a string
void capitalize_first(char *str) {
    if (str[0] == 'a' || str[0] == 'A') {
        str[0] = str[0] - 'a';
    }
}

// Function to remove duplicates from a string
void remove_dups(char *str) {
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

// Function to check if a string is palindrome or not
int is_palindrome(char *str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i] != str[j]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char str[] = "Happy coding!";

    // Reverse the string
    reverse_str(str);
    printf("%s\n", str);

    // Capitalize the first letter
    capitalize_first(str);
    printf("%s\n", str);

    // Remove duplicates
    remove_dups(str);
    printf("%s\n", str);

    // Check if the string is palindrome
    if (is_palindrome(str)) {
        printf("The string is a palindrome! \n");
    } else {
        printf("The string is not a palindrome. \n");
    }

    return 0;
}