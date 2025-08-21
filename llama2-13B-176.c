//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_GREETING_LEN 50

// Structure to store name and greeting
typedef struct {
    char name[MAX_NAME_LEN];
    char greeting[MAX_GREETING_LEN];
} person_t;

// Function to generate a random greeting
void generate_greeting(person_t *person) {
    int rnd_num = rand() % 10;
    switch (rnd_num) {
        case 0:
            strcpy(person->greeting, "Hello, my dear friend!");
            break;
        case 1:
            strcpy(person->greeting, "Hi there, how are you?");
            break;
        case 2:
            strcpy(person->greeting, "Hey, what's up?");
            break;
        default:
            strcpy(person->greeting, "Random greeting!");
            break;
    }
}

// Function to print the name and greeting
void print_name_greeting(person_t *person) {
    printf("Hello, my name is %s and my greeting is %s\n", person->name, person->greeting);
}

int main() {
    person_t person;
    char name[MAX_NAME_LEN];
    char greeting[MAX_GREETING_LEN];

    // Ask the user for their name
    printf("What is your name? ");
    fgets(name, MAX_NAME_LEN, stdin);

    // Generate a random greeting
    generate_greeting(&person);

    // Print the name and greeting
    print_name_greeting(&person);

    return 0;
}