//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        temp = str[i];
        str[i] = str[strlen(str) - i - 1];
        str[strlen(str) - i - 1] = temp;
    }
}

// Function to remove duplicates from a string
void remove_duplicates(char *str) {
    int i, j;
    char temp[2];

    for (i = 0; i < strlen(str); i++) {
        temp[0] = str[i];
        for (j = i + 1; j < strlen(str); j++) {
            if (str[j] == temp[0]) {
                str[j] = '\0';
            } else {
                temp[1] = str[j];
                str[j] = '\0';
                break;
            }
        }
    }
}

int main() {
    char str[MAX_LENGTH];

    // Get a string from the user
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    // Reverse the string
    reverse_string(str);

    // Remove duplicates from the string
    remove_duplicates(str);

    // Print the resulting string
    printf("The reversed and deduplicated string is: %s\n", str);

    return 0;
}