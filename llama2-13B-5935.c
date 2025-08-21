//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

// Function to get user input
int get_user_input(const char* prompt, int* result) {
    char user_input[100];
    printf("%s", prompt);
    fgets(user_input, 100, stdin);
    *result = atoi(user_input);
    return 0;
}

// Function to validate user input
int validate_input(int age) {
    if (age < 0 || age > MAX_AGE) {
        printf("Invalid age. Please enter a positive integer less than or equal to %d.\n", MAX_AGE);
        return 1;
    }
    return 0;
}

int main() {
    int age;
    char name[MAX_NAME_LEN];

    // Get user name
    printf("What is your name? ");
    if (get_user_input("Enter your name: ", &name[0]) != 0) {
        // Handle error
        printf("Invalid name. Please enter a string less than or equal to %d characters.\n", MAX_NAME_LEN);
        return 1;
    }

    // Get user age
    printf("How old are you? ");
    if (get_user_input("Enter your age: ", &age) != 0) {
        // Handle error
        if (validate_input(age) == 1) {
            printf("Invalid age. Please enter a positive integer less than or equal to %d.\n", MAX_AGE);
            return 1;
        }
    }

    // Print greeting
    printf("Hello, %s! You are %d years old.\n", name, age);

    // Simulate a random error
    int random_error = (int)rand() % 2;
    if (random_error == 1) {
        printf("Oops, it looks like there was a random error. Please try again.\n");
        return 1;
    }

    return 0;
}