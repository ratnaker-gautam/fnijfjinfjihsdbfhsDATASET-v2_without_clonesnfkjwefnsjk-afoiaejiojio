//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 100
#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 140

// Function to sanitize user input
void sanitize_input(char *input, int max_length) {
    int i, j;
    for (i = 0; i < strlen(input); i++) {
        if (isalnum(input[i])) {
            // Keep alphanumeric characters
            input[i] = tolower(input[i]);
        } else if (input[i] == ' ' || input[i] == '\'' || input[i] == '`' || input[i] == '!' || input[i] == '.' || input[i] == '?' || input[i] == ',' || input[i] == ';' || input[i] == ':' || input[i] == ')' || input[i] == '(') {
            // Keep special characters and single quotes
            input[i] = input[i];
        } else {
            // Remove other characters
            for (j = i; j < max_length; j++) {
                input[j] = input[j + 1];
            }
            // Set the null terminator
            input[max_length - 1] = '\0';
            // Decrement the length counter
            max_length--;
            i--;
        }
    }
}

int main() {
    char name[MAX_NAME_LENGTH + 1];
    char message[MAX_MESSAGE_LENGTH + 1];

    printf("My dear, please enter your name:\n");
    fgets(name, sizeof(name), stdin);
    sanitize_input(name, MAX_NAME_LENGTH);

    printf("And what would you like to say to me, %s?\n", name);
    fgets(message, sizeof(message), stdin);
    sanitize_input(message, MAX_MESSAGE_LENGTH);

    printf("\nYour message, %s, has been safely received:\n", name);
    printf("%s\n", message);

    return 0;
}