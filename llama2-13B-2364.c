//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_NAME_LEN 20
#define MAX_PHONE_LEN 20
#define MAX_ADDRESS_LEN 50

// Structure to hold contact information
struct contact {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    char address[MAX_ADDRESS_LEN];
};

// Function to read contact information from a file
struct contact read_contact(const char* file_name) {
    struct contact contact;
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Failed to open file");
        return contact;
    }
    // Read name, phone, and address from file
    fscanf(file, "%19s %19s %49s", contact.name, contact.phone, contact.address);
    fclose(file);
    return contact;
}

// Function to write contact information to a file
void write_contact(const char* file_name, const struct contact contact) {
    FILE* file = fopen(file_name, "w");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }
    // Write name, phone, and address to file
    fprintf(file, "%19s %19s %49s", contact.name, contact.phone, contact.address);
    fclose(file);
}

int main() {
    // Read contact information from a file
    struct contact contact = read_contact("contacts.txt");
    if (contact.name == NULL || contact.phone == NULL || contact.address == NULL) {
        printf("Failed to read contact information\n");
        return 1;
    }
    printf("Name: %s\nPhone: %s\nAddress: %s\n", contact.name, contact.phone, contact.address);

    // Modify contact information
    contact.name[0] = 'N';
    contact.phone[0] = '0';
    contact.address[0] = 'A';

    // Write modified contact information to a file
    write_contact("modified_contacts.txt", contact);

    return 0;
}