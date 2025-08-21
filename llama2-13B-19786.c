//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to reverse a string
void reverse_string(char *str) {
    char *temp = str;
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        char temp_char = str[i];
        str[i] = str[j];
        str[j] = temp_char;
    }
}

// Function to remove duplicates from a string
void remove_duplicates(char *str) {
    char *temp = str;
    int i, j;

    for (i = 0, j = 0; temp[i] != '\0'; i++) {
        if (strchr(temp, temp[i]) == NULL) {
            temp[j] = temp[i];
            j++;
        }
    }
    str = temp;
}

// Function to convert string to uppercase
void to_uppercase(char *str) {
    char *temp = str;
    int i;

    for (i = 0; temp[i] != '\0'; i++) {
        temp[i] = toupper(temp[i]);
    }
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog";

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Remove duplicates from the string
    remove_duplicates(str);
    printf("String after removing duplicates: %s\n", str);

    // Convert the string to uppercase
    to_uppercase(str);
    printf("String in uppercase: %s\n", str);

    return 0;
}