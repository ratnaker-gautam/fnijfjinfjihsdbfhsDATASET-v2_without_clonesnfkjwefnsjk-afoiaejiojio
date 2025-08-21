//LLAMA2-13B DATASET v1.0 Category: Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

// Function to print a banner with the program name and version
void print_banner(const char* program_name, const char* version) {
    printf("-------------------------------------------------\n");
    printf(" %s %s\n", program_name, version);
    printf("-------------------------------------------------\n");
}

// Function to get user input and validate it
int get_user_input(const char* prompt, int* result) {
    char input_str[20];
    printf("%s: ", prompt);
    fgets(input_str, sizeof(input_str), stdin);
    *result = atoi(input_str);
    return *result;
}

// Function to print a message and exit the program
void print_message_and_exit(const char* message) {
    printf("%s\n", message);
    exit(EXIT_SUCCESS);
}

int main() {
    // Print banner with program name and version
    print_banner("Configurable C Program", "1.0");

    // Get user input for name and age
    int name_len = get_user_input("Enter your name: ", MAX_NAME_LEN);
    int age = get_user_input("Enter your age: ", MAX_AGE);

    // Validate input
    if (name_len < 1 || name_len > MAX_NAME_LEN) {
        print_message_and_exit("Name length must be between 1 and " __STRING(MAX_NAME_LEN) ".");
    }

    if (age < 1 || age > MAX_AGE) {
        print_message_and_exit("Age must be between 1 and " __STRING(MAX_AGE) ".");
    }

    // Print greeting
    printf("Hello, %s! You are %d years old.\n", name_len, age);

    // Print a message and exit the program
    print_message_and_exit("Thank you for using this configurable C program!");

    return EXIT_SUCCESS;
}