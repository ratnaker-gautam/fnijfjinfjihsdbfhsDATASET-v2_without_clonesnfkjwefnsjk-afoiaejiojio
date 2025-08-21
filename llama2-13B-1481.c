//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: shocked
// This program will blow your mind! 🤯

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Global variables
const int MAX_NAME_LENGTH = 256;
const int MAX_PHONE_NUMBER_LENGTH = 20;

// Function to read a name and phone number from the user
void get_contact_info(char *name, char *phone_number) {
    printf("Enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    printf("Enter your phone number: ");
    fgets(phone_number, MAX_PHONE_NUMBER_LENGTH, stdin);
}

// Function to print the contact information
void print_contact_info(char *name, char *phone_number) {
    printf("Your name is: %s\n", name);
    printf("Your phone number is: %s\n", phone_number);
}

// Array to store the contact information
char contact_info[10][256][20];

// Function to store the contact information in the array
void add_contact(char *name, char *phone_number) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strlen(contact_info[i][0]) == 0) {
            strcpy(contact_info[i][0], name);
            strcpy(contact_info[i][1], phone_number);
            break;
        }
    }
}

// Function to display the contact information
void display_contact_info() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("Contact %d:\n", i + 1);
        printf("Name: %s\n", contact_info[i][0]);
        printf("Phone number: %s\n", contact_info[i][1]);
    }
}

int main() {
    // Initialize the array with empty strings
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 2; j++) {
            strcpy(contact_info[i][j], "");
        }
    }

    // Ask the user for the contact information
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    get_contact_info(name, phone_number);

    // Add the contact information to the array
    add_contact(name, phone_number);

    // Display the contact information
    display_contact_info();

    return 0;
}