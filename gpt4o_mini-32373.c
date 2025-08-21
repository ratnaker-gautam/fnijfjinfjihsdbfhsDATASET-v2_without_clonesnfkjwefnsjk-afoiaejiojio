//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: configurable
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
    Contact contacts[MAX_ENTRIES];
    int count;
} PhoneBook;

/* Function Prototypes */
void add_contact(PhoneBook *pb);
void view_contacts(PhoneBook *pb);
void delete_contact(PhoneBook *pb);
void search_contact(PhoneBook *pb);
void save_contacts(PhoneBook *pb, const char *filename);
void load_contacts(PhoneBook *pb, const char *filename);
void display_menu();
int get_choice();

int main() {
    PhoneBook pb;
    pb.count = 0;
    int choice;
    const char *filename = "contacts.txt";

    load_contacts(&pb, filename);

    while (1) {
        display_menu();
        choice = get_choice();

        switch (choice) {
            case 1:
                add_contact(&pb);
                break;
            case 2:
                view_contacts(&pb);
                break;
            case 3:
                delete_contact(&pb);
                break;
            case 4:
                search_contact(&pb);
                break;
            case 5:
                save_contacts(&pb, filename);
                break;
            case 6:
                printf("Exiting the program. Goodbye!\n");
                save_contacts(&pb, filename);
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }
    return 0;
}

void add_contact(PhoneBook *pb) {
    if (pb->count >= MAX_ENTRIES) {
        printf("Phonebook is full! Cannot add more contacts.\n");
        return;
    }

    printf("Enter name: ");
    scanf(" %[^\n]", pb->contacts[pb->count].name);
    printf("Enter phone number: ");
    scanf(" %[^\n]", pb->contacts[pb->count].phone);
    pb->count++;
    printf("Contact added successfully!\n");
}

void view_contacts(PhoneBook *pb) {
    if (pb->count == 0) {
        printf("No contacts available.\n");
        return;
    }

    printf("\nContacts List:\n");
    for (int i = 0; i < pb->count; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
    printf("\n");
}

void delete_contact(PhoneBook *pb) {
    if (pb->count == 0) {
        printf("No contacts available to delete.\n");
        return;
    }

    int index;
    printf("Enter the index of the contact to delete: ");
    scanf("%d", &index);
    index--;  // Adjust for 0-indexing

    if (index < 0 || index >= pb->count) {
        printf("Invalid index! Please try again.\n");
        return;
    }

    for (int i = index; i < pb->count - 1; i++) {
        pb->contacts[i] = pb->contacts[i + 1];
    }
    pb->count--;
    printf("Contact deleted successfully!\n");
}

void search_contact(PhoneBook *pb) {
    if (pb->count == 0) {
        printf("No contacts available to search.\n");
        return;
    }

    char query[NAME_LENGTH];
    printf("Enter name to search: ");
    scanf(" %[^\n]", query);

    int found = 0;
    for (int i = 0; i < pb->count; i++) {
        if (strstr(pb->contacts[i].name, query) != NULL) {
            printf("Found: Name: %s, Phone: %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            found = 1;
        }
    }
    if (!found) {
        printf("No contacts found with the name '%s'.\n", query);
    }
}

void save_contacts(PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file for saving contacts.\n");
        return;
    }

    for (int i = 0; i < pb->count; i++) {
        fprintf(file, "%s;%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved successfully!\n");
}

void load_contacts(PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No previous contacts found. Starting fresh!\n");
        return;
    }

    while (!feof(file) && pb->count < MAX_ENTRIES) {
        fscanf(file, " %49[^;]; %14[^\n]\n", pb->contacts[pb->count].name, pb->contacts[pb->count].phone);
        pb->count++;
    }
    fclose(file);
    printf("Contacts loaded successfully!\n");
}

void display_menu() {
    printf("\nPhone Book Menu:\n");
    printf("1. Add Contact\n");
    printf("2. View Contacts\n");
    printf("3. Delete Contact\n");
    printf("4. Search Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

int get_choice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}