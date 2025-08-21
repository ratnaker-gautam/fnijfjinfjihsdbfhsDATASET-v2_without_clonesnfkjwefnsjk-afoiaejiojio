//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 50
#define MAX_PHONE_NUM_LEN 20
#define MAX_ADDRESS_LEN 100

// Structure to store contact information
typedef struct {
    char name[MAX_NAME_LEN];
    char phone_number[MAX_PHONE_NUM_LEN];
    char address[MAX_ADDRESS_LEN];
} contact_t;

// Function to generate a random phone number
void generate_phone_number(char *phone_number) {
    int i, j;
    for (i = 0; i < MAX_PHONE_NUM_LEN; i++) {
        phone_number[i] = '0' + (rand() % 10);
    }
}

// Function to generate a random address
void generate_address(char *address) {
    int i, j;
    for (i = 0; i < MAX_ADDRESS_LEN; i++) {
        address[i] = 'A' + (rand() % 26);
    }
}

// Function to insert a new contact into the phone book
void insert_contact(contact_t *phone_book, int num_contacts) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        // Generate a random name, phone number, and address
        char name[MAX_NAME_LEN];
        generate_phone_number(phone_book[i].phone_number);
        generate_address(phone_book[i].address);
        strcpy(phone_book[i].name, name);
        phone_book[i].phone_number[0] = '0' + (rand() % 10);
        phone_book[i].address[0] = 'A' + (rand() % 26);
        // Insert the new contact into the phone book
        for (int j = num_contacts; j > i; j--) {
            phone_book[j] = phone_book[j - 1];
        }
        phone_book[i] = phone_book[num_contacts - 1];
        num_contacts++;
    }
}

// Function to search for a contact in the phone book
int search_contact(contact_t *phone_book, int num_contacts, char *name) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    int num_contacts = 0;
    contact_t phone_book[10];

    // Insert some contacts into the phone book
    insert_contact(phone_book, 10);

    // Search for a contact
    int found = search_contact(phone_book, num_contacts, "John Doe");
    if (found != -1) {
        printf("Found contact %s\n", phone_book[found].name);
    } else {
        printf("No contact found\n");
    }

    return 0;
}