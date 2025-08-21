//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1000

// Function to sanitize user input
void sanitize_input(char* input) {
    int i = 0;
    while (i < strlen(input)) {
        if (!isalnum(input[i])) {
            input[i] = '\0';
        }
        i++;
    }
}

// Function to validate user input
int validate_input(char* input) {
    int i = 0;
    while (i < strlen(input)) {
        if (!isalnum(input[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to prompt user for input and sanitize it
char* get_input(char* prompt) {
    char input[MAX_INPUT_LENGTH];
    printf("%s", prompt);
    fgets(input, MAX_INPUT_LENGTH, stdin);
    sanitize_input(input);
    return input;
}

// Function to prompt user for a number and validate it
int get_number(char* prompt) {
    char input[MAX_INPUT_LENGTH];
    int num;
    while (1) {
        printf("%s", prompt);
        fgets(input, MAX_INPUT_LENGTH, stdin);
        num = atoi(input);
        if (num <= 0) {
            printf("Invalid input. Please enter a positive integer.\n");
        } else {
            break;
        }
    }
    return num;
}

// Function to prompt user for a choice and validate it
char get_choice(char* prompt) {
    char input[MAX_INPUT_LENGTH];
    char choice;
    while (1) {
        printf("%s", prompt);
        fgets(input, MAX_INPUT_LENGTH, stdin);
        if (strlen(input) == 1 && isalpha(input[0])) {
            choice = tolower(input[0]);
            break;
        } else {
            printf("Invalid input. Please enter a single letter.\n");
        }
    }
    return choice;
}

int main() {
    char* name;
    int age;
    char choice;

    // Prompt user for name and sanitize input
    name = get_input("Enter your name: ");
    printf("Hello, %s!\n", name);

    // Prompt user for age and validate input
    age = get_number("Enter your age: ");
    printf("You are %d years old.\n", age);

    // Prompt user for a choice and validate input
    printf("Would you like to continue? (y/n)\n");
    choice = get_choice("Enter your choice: ");
    if (choice == 'y') {
        printf("Continuing...\n");
    } else {
        printf("Exiting program.\n");
    }

    return 0;
}