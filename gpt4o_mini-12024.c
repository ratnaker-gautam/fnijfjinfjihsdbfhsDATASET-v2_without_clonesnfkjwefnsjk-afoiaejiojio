//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

typedef struct {
    Contact *contacts;
    size_t size;
} PhoneBook;

void initializePhoneBook(PhoneBook *pb) {
    pb->contacts = (Contact *)malloc(MAX_ENTRIES * sizeof(Contact));
    if (pb->contacts == NULL) {
        printf("Memory allocation failed while initializing phone book.\n");
        exit(EXIT_FAILURE);
    }
    pb->size = 0;
}

void addContact(PhoneBook *pb, const char *name, const char *phone) {
    if (pb->size < MAX_ENTRIES) {
        strncpy(pb->contacts[pb->size].name, name, NAME_LENGTH);
        strncpy(pb->contacts[pb->size].phone, phone, PHONE_LENGTH);
        pb->size++;
        printf("Added contact: %s, %s\n", name, phone);
    } else {
        printf("Phone book is full! Cannot add more entries.\n");
    }
}

void viewContacts(const PhoneBook *pb) {
    if (pb->size == 0) {
        printf("The phone book is empty.\n");
        return;
    }
    printf("Contacts in your phone book:\n");
    for (size_t i = 0; i < pb->size; ++i) {
        printf("Name: %s, Phone: %s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
}

void deleteContact(PhoneBook *pb, const char *name) {
    for (size_t i = 0; i < pb->size; ++i) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            pb->contacts[i] = pb->contacts[pb->size - 1]; // Replace with last contact
            pb->size--;
            printf("Deleted contact: %s\n", name);
            return;
        }
    }
    printf("Contact %s not found!\n", name);
}

void cleanupPhoneBook(PhoneBook *pb) {
    free(pb->contacts);
    pb->contacts = NULL; // Good practice to avoid dangling pointer
    pb->size = 0;
    printf("Memory cleaned up and phone book is closed. Thank you for using it!\n");
}

int main() {
    PhoneBook pb;
    initializePhoneBook(&pb);

    addContact(&pb, "Alice Johnson", "123-456-7890");
    addContact(&pb, "Bob Smith", "987-654-3210");
    viewContacts(&pb);

    deleteContact(&pb, "Alice Johnson");
    viewContacts(&pb);

    cleanupPhoneBook(&pb);
    return 0;
}