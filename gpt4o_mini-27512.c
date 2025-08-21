//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int total_contacts;
} PhoneBook;

void add_contact(PhoneBook *book);
void view_contacts(PhoneBook *book);
void delete_contact(PhoneBook *book);

int main() {
    PhoneBook phoneBooks[5]; // Assuming a maximum of 5 players
    int numPlayers = 0;
    int playerChoice = 0;
    int exit = 0;

    // Initialize phone books
    for (int i = 0; i < 5; i++) {
        phoneBooks[i].total_contacts = 0;
    }

    printf("Welcome to the Multiplayer Phone Book!\n");

    while (!exit) {
        printf("\nSelect a player (0-4), or -1 to exit: ");
        scanf("%d", &playerChoice);

        if (playerChoice == -1) {
            exit = 1;
            continue;
        } else if (playerChoice < 0 || playerChoice > 4) {
            printf("Invalid player choice. Please select a valid player.\n");
            continue;
        }

        printf("\nPlayer %d, what would you like to do?\n", playerChoice);
        printf("1. Add Contact\n");
        printf("2. View Contacts\n");
        printf("3. Delete Contact\n");
        printf("4. Switch Player\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_contact(&phoneBooks[playerChoice]);
                break;
            case 2:
                view_contacts(&phoneBooks[playerChoice]);
                break;
            case 3:
                delete_contact(&phoneBooks[playerChoice]);
                break;
            case 4:
                // Continue to next iteration to switch player
                break;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    }

    printf("Exiting the Phone Book. Goodbye!\n");
    return 0;
}

void add_contact(PhoneBook *book) {
    if (book->total_contacts >= MAX_CONTACTS) {
        printf("Phone book is full! Cannot add more contacts.\n");
        return;
    }

    Contact new_contact;
    printf("Enter name: ");
    scanf("%s", new_contact.name);
    printf("Enter phone number: ");
    scanf("%s", new_contact.phone);

    book->contacts[book->total_contacts] = new_contact;
    book->total_contacts++;
    printf("Contact added successfully!\n");
}

void view_contacts(PhoneBook *book) {
    if (book->total_contacts == 0) {
        printf("No contacts found.\n");
        return;
    }

    printf("\nContacts:\n");
    for (int i = 0; i < book->total_contacts; i++) {
        printf("%d. %s - %s\n", i + 1, book->contacts[i].name, book->contacts[i].phone);
    }
}

void delete_contact(PhoneBook *book) {
    if (book->total_contacts == 0) {
        printf("No contacts to delete.\n");
        return;
    }

    int index;
    view_contacts(book);
    printf("Enter the contact number to delete: ");
    scanf("%d", &index);
    
    if (index < 1 || index > book->total_contacts) {
        printf("Invalid contact number.\n");
        return;
    }

    // Shift contacts to remove the selected contact.
    for (int i = index - 1; i < book->total_contacts - 1; i++) {
        book->contacts[i] = book->contacts[i + 1];
    }
    book->total_contacts--;
    printf("Contact deleted successfully!\n");
}