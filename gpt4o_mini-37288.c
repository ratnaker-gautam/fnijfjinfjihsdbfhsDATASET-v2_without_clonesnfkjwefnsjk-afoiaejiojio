//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int count;
} PhoneBook;

void initializePhoneBook(PhoneBook *pb) {
    pb->count = 0;
}

void addContact(PhoneBook *pb, const char *name, const char *phone) {
    if (pb->count < MAX_CONTACTS) {
        strncpy(pb->contacts[pb->count].name, name, NAME_LENGTH);
        strncpy(pb->contacts[pb->count].phone, phone, PHONE_LENGTH);
        pb->count++;
        printf("Contact added: %s, %s\n", name, phone);
    } else {
        printf("Phone book is full, cannot add more contacts.\n");
    }
}

void listContacts(const PhoneBook *pb) {
    printf("\nContacts List:\n");
    for (int i = 0; i < pb->count; i++) {
        printf("%d: %s - %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
}

int findContactIndex(const PhoneBook *pb, const char *name) {
    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void deleteContact(PhoneBook *pb, const char *name) {
    int index = findContactIndex(pb, name);
    if (index != -1) {
        for (int i = index; i < pb->count - 1; i++) {
            pb->contacts[i] = pb->contacts[i + 1];
        }
        pb->count--;
        printf("Contact %s deleted.\n", name);
    } else {
        printf("Contact %s not found.\n", name);
    }
}

void updateContact(PhoneBook *pb, const char *name, const char *newPhone) {
    int index = findContactIndex(pb, name);
    if (index != -1) {
        strncpy(pb->contacts[index].phone, newPhone, PHONE_LENGTH);
        printf("Contact %s updated with new phone %s.\n", name, newPhone);
    } else {
        printf("Contact %s not found.\n", name);
    }
}

void saveToFile(const PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < pb->count; i++) {
        fprintf(file, "%s,%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    
    fclose(file);
    printf("Contacts saved to %s.\n", filename);
}

void loadFromFile(PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("No existing file found, starting fresh.\n");
        return;
    }
    
    char buffer[NAME_LENGTH + PHONE_LENGTH + 1];
    while (fgets(buffer, sizeof(buffer), file) && pb->count < MAX_CONTACTS) {
        char *name = strtok(buffer, ",");
        char *phone = strtok(NULL, "\n");
        if (name && phone) {
            addContact(pb, name, phone);
        }
    }
    
    fclose(file);
}

int main() {
    PhoneBook myPhoneBook;
    initializePhoneBook(&myPhoneBook);

    loadFromFile(&myPhoneBook, "contacts.txt");

    int choice;
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];

    do {
        printf("\nPhone Book Menu:\n");
        printf("1. Add Contact\n");
        printf("2. List Contacts\n");
        printf("3. Update Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Save Contacts to File\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline buffer

        switch (choice) {
            case 1:
                printf("Enter name: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove trailing newline

                printf("Enter phone number: ");
                fgets(phone, PHONE_LENGTH, stdin);
                phone[strcspn(phone, "\n")] = 0; // Remove trailing newline

                addContact(&myPhoneBook, name, phone);
                break;
            case 2:
                listContacts(&myPhoneBook);
                break;
            case 3:
                printf("Enter name of the contact to update: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove trailing newline

                printf("Enter new phone number: ");
                fgets(phone, PHONE_LENGTH, stdin);
                phone[strcspn(phone, "\n")] = 0; // Remove trailing newline

                updateContact(&myPhoneBook, name, phone);
                break;
            case 4:
                printf("Enter name of the contact to delete: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove trailing newline

                deleteContact(&myPhoneBook, name);
                break;
            case 5:
                saveToFile(&myPhoneBook, "contacts.txt");
                break;
            case 6:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}