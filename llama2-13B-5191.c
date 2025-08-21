//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        j = strlen(str) - i - 1;
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to remove duplicates from a string
void remove_duplicates(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        j = i + 1;
        while (j < strlen(str)) {
            if (str[i] != str[j]) {
                break;
            }
            j++;
        }
        if (j == strlen(str)) {
            str[i] = '\0';
        }
    }
}

// Function to convert a string to uppercase
void to_uppercase(char *str) {
    int i;
    for (i = 0; i < strlen(str); i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    int i;
    for (i = 0; i < strlen(str); i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    char str[] = "Hello, World!";
    char *p;

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Remove duplicates from the string
    remove_duplicates(str);
    printf("String after removing duplicates: %s\n", str);

    // Convert the string to uppercase
    to_uppercase(str);
    printf("String in uppercase: %s\n", str);

    // Convert the string to lowercase
    to_lowercase(str);
    printf("String in lowercase: %s\n", str);

    // Check if the string is palindrome
    p = str;
    while (*p != '\0') {
        if (*p != *(p + strlen(str) - 1)) {
            break;
        }
        p++;
    }
    if (*p == '\0') {
        printf("String is palindrome\n");
    } else {
        printf("String is not palindrome\n");
    }

    return 0;
}