//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PHONEBOOK_SIZE 1000
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

struct phonebook {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

// Function to generate a random name and phone number
void generate_random_info(struct phonebook *phonebook) {
    char random_name[MAX_NAME_LENGTH];
    char random_phone_number[MAX_PHONE_NUMBER_LENGTH];

    // Generate a random name
    for (int i = 0; i < MAX_NAME_LENGTH; i++) {
        random_name[i] = 'A' + (rand() % 26);
    }

    // Generate a random phone number
    for (int i = 0; i < MAX_PHONE_NUMBER_LENGTH; i++) {
        random_phone_number[i] = '0' + (rand() % 10);
    }

    // Assign the random name and phone number to the phonebook structure
    strcpy(phonebook->name, random_name);
    strcpy(phonebook->phone_number, random_phone_number);
}

// Function to print the phonebook
void print_phonebook(struct phonebook phonebook[PHONEBOOK_SIZE]) {
    for (int i = 0; i < PHONEBOOK_SIZE; i++) {
        printf("%d. %s %s\n", i + 1, phonebook[i].name, phonebook[i].phone_number);
    }
}

int main() {
    // Create an array of phonebook structures
    struct phonebook phonebook[PHONEBOOK_SIZE];

    // Initialize the phonebook structures with random names and phone numbers
    for (int i = 0; i < PHONEBOOK_SIZE; i++) {
        generate_random_info(&phonebook[i]);
    }

    // Print the phonebook
    print_phonebook(phonebook);

    return 0;
}