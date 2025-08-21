//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 100

// Function to reverse a string
void reverse_str(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        temp = str[i];
        str[i] = str[strlen(str) - i - 1];
        str[strlen(str) - i - 1] = temp;
    }
}

// Function to capitalize each word in a string
void capitalize_words(char *str) {
    int i, j;
    char word[MAX_STR_LEN];

    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ' || str[i] == '\n') {
            // Check if the current character is a space or a newline
            if (i < strlen(str) - 1) {
                // If it is, then check if the next character is a word
                for (j = i + 1; j < strlen(str); j++) {
                    if (str[j] == ' ' || str[j] == '\n') {
                        // If the next character is a space or a newline, then
                        // capitalize the current word
                        word[0] = str[i];
                        word[1] = str[i + 1];
                        strcpy(str + i, word);
                        i += 2;
                        break;
                    }
                }
            }
        }
    }
}

int main() {
    char str[MAX_STR_LEN];

    // Get the input string from the user
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Reverse the string
    reverse_str(str);

    // Capitalize each word in the string
    capitalize_words(str);

    // Print the modified string
    printf("Modified string: %s\n", str);

    return 0;
}