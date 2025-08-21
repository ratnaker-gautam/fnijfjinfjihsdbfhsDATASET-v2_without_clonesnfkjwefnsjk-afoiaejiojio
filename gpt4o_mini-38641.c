//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: ultraprecise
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
    int count;
} PhoneBook;

void initialize_phone_book(PhoneBook *pb) {
    pb->count = 0;
}

int add_contact(PhoneBook *pb, const char *name, const char *phone) {
    if (pb->count >= MAX_CONTACTS) {
        return -1; // Phonebook full
    }
    strncpy(pb->contacts[pb->count].name, name, NAME_LENGTH);
    strncpy(pb->contacts[pb->count].phone, phone, PHONE_LENGTH);
    pb->count++;
    return 0; // Success
}

void list_contacts(const PhoneBook *pb) {
    printf("\nPhone Book Contacts:\n");
    printf("---------------------\n");
    for (int i = 0; i < pb->count; i++) {
        printf("%d: %s - %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
}

int search_contact(const PhoneBook *pb, const char *name) {
    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            return i; // Return index of the found contact
        }
    }
    return -1; // Not found
}

int delete_contact(PhoneBook *pb, int index) {
    if (index < 0 || index >= pb->count) {
        return -1; // Invalid index
    }
    for (int i = index; i < pb->count - 1; i++) {
        pb->contacts[i] = pb->contacts[i + 1];
    }
    pb->count--;
    return 0; // Success
}

void save_contacts(const PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file for writing");
        return;
    }
    for (int i = 0; i < pb->count; i++) {
        fprintf(file, "%s,%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    fclose(file);
}

void load_contacts(PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file for reading");
        return;
    }
    while (fscanf(file, "%49[^,],%14[^\n]\n", pb->contacts[pb->count].name, pb->contacts[pb->count].phone) == 2) {
        pb->count++;
        if (pb->count >= MAX_CONTACTS) break;
    }
    fclose(file);
}

void display_menu() {
    printf("\nPhone Book Menu:\n");
    printf("1. Add Contact\n");
    printf("2. List Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Load Contacts\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

int main() {
    PhoneBook pb;
    initialize_phone_book(&pb);

    int choice;
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
    char filename[] = "contacts.txt";

    while (1) {
        display_menu();
        scanf("%d", &choice);
        getchar(); // Clear newline character

        switch (choice) {
            case 1: // Add Contact
                printf("Enter name: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline
                printf("Enter phone: ");
                fgets(phone, PHONE_LENGTH, stdin);
                phone[strcspn(phone, "\n")] = 0; // Remove newline
                if (add_contact(&pb, name, phone) == 0)
                    printf("Contact added successfully.\n");
                else
                    printf("Error: Phonebook is full.\n");
                break;

            case 2: // List Contacts
                list_contacts(&pb);
                break;

            case 3: // Search Contact
                printf("Enter name to search: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0;
                int index;
                index = search_contact(&pb, name);
                if (index != -1)
                    printf("Found: %s - %s\n", pb.contacts[index].name, pb.contacts[index].phone);
                else
                    printf("Contact not found.\n");
                break;

            case 4: // Delete Contact
                printf("Enter contact number to delete: ");
                int num;
                scanf("%d", &num);
                if (delete_contact(&pb, num - 1) == 0)
                    printf("Contact deleted successfully.\n");
                else
                    printf("Error: Invalid contact number.\n");
                break;

            case 5: // Save Contacts
                save_contacts(&pb, filename);
                printf("Contacts saved to %s\n", filename);
                break;

            case 6: // Load Contacts
                load_contacts(&pb, filename);
                printf("Contacts loaded from %s\n", filename);
                break;

            case 0: // Exit
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
    }

    return 0;
}