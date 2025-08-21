//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define some constants and variables
#define MAX_NAME_LENGTH 255
#define MAX_GREETING_LENGTH 100
#define MAX_NUMBER_OF_GREETINGS 10

// Structure to store a name and a greeting
typedef struct {
    char name[MAX_NAME_LENGTH];
    char greeting[MAX_GREETING_LENGTH];
} greeting_t;

// Function to get a name from the user
void get_name(greeting_t *greeting) {
    printf("Hello! Please enter your name: ");
    fgets(greeting->name, MAX_NAME_LENGTH, stdin);
}

// Function to generate a random greeting
void generate_greeting(greeting_t *greeting) {
    srand(time(NULL));
    int num = rand() % MAX_NUMBER_OF_GREETINGS;
    switch (num) {
        case 0:
            strcpy(greeting->greeting, "Happy birthday!");
            break;
        case 1:
            strcpy(greeting->greeting, "Have a fantastic day!");
            break;
        case 2:
            strcpy(greeting->greeting, "You're amazing!");
            break;
        default:
            strcpy(greeting->greeting, "Hello, wonderful person!");
            break;
    }
}

int main() {
    greeting_t greeting;

    // Get the name from the user
    get_name(&greeting);

    // Generate a random greeting
    generate_greeting(&greeting);

    // Print the greeting
    printf("%s %s\n", greeting.name, greeting.greeting);

    return 0;
}