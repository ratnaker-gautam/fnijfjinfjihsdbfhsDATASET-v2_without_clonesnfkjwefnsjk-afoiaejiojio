//Falcon-180B DATASET v1.0 Category: Error handling ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

void my_error(char *message) {
    printf("Error: %s\n", message);
    exit(1);
}

int main() {
    char input[MAX_SIZE];
    char *token;
    int count = 0;

    printf("Welcome to the Happy Error Handling Program!\n");
    printf("Please enter a string: ");
    fgets(input, MAX_SIZE, stdin);

    // Check if input is empty
    if (input[0] == '\n') {
        my_error("Input is empty!");
    }

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Count number of words in input
    token = strtok(input, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }

    // Check if count is zero
    if (count == 0) {
        my_error("Input contains no words!");
    }

    // Check if input contains only numbers
    int is_number = 1;
    for (int i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            is_number = 0;
            break;
        }
    }
    if (is_number) {
        my_error("Input contains only numbers!");
    }

    // Check if input contains only letters
    int is_letter = 1;
    for (int i = 0; i < strlen(input); i++) {
        if (!isalpha(input[i])) {
            is_letter = 0;
            break;
        }
    }
    if (is_letter) {
        my_error("Input contains only letters!");
    }

    // Check if input contains both letters and numbers
    int has_letter = 0;
    int has_number = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            has_letter = 1;
        } else if (isdigit(input[i])) {
            has_number = 1;
        }
    }
    if (!has_letter ||!has_number) {
        my_error("Input must contain both letters and numbers!");
    }

    printf("Congratulations! Your input passed all the error checks!\n");
    printf("Your input contains %d words.\n", count);

    return 0;
}