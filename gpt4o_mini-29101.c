//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define NUM_LENGTH 15
#define EMAIL_LENGTH 100

typedef struct {
    char name[NAME_LENGTH];
    char number[NUM_LENGTH];
    char email[EMAIL_LENGTH];
    char alias[NAME_LENGTH]; // Cyberpunk touch - street names or aliases
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int count;
} PhoneBook;

void initializePhoneBook(PhoneBook *pb) {
    pb->count = 0;
}

int addContact(PhoneBook *pb, char *name, char *number, char *email, char *alias) {
    if (pb->count >= MAX_CONTACTS) {
        printf("Matrix Full! Can't add more contacts.\n");
        return -1;
    }
    strcpy(pb->contacts[pb->count].name, name);
    strcpy(pb->contacts[pb->count].number, number);
    strcpy(pb->contacts[pb->count].email, email);
    strcpy(pb->contacts[pb->count].alias, alias);
    pb->count++;
    return 0;
}

void listContacts(PhoneBook *pb) {
    if (pb->count == 0) {
        printf("No contacts found in the shadowy alleys.\n");
        return;
    }
    printf("\n--- Cyberpunk Phone Book ---\n");
    for (int i = 0; i < pb->count; i++) {
        printf("Contact %d: [%s] - %s, Email: %s, Alias: %s\n", 
               i + 1, pb->contacts[i].name, pb->contacts[i].number, pb->contacts[i].email, pb->contacts[i].alias);
    }
    printf("-----------------------------\n");
}

void searchContact(PhoneBook *pb, char *term) {
    int found = 0;
    printf("\n--- Search Results for '%s' ---\n", term);
    for (int i = 0; i < pb->count; i++) {
        if (strstr(pb->contacts[i].name, term) || strstr(pb->contacts[i].alias, term)) {
            found = 1;
            printf("Found: [%s] - %s, Email: %s, Alias: %s\n", 
                   pb->contacts[i].name, pb->contacts[i].number, pb->contacts[i].email, pb->contacts[i].alias);
        }
    }
    if (!found) {
        printf("No results found in the neon-lit data streams.\n");
    }
    printf("-----------------------------\n");
}

void deleteContact(PhoneBook *pb, int index) {
    if (index < 0 || index >= pb->count) {
        printf("Invalid index, lost in the code.\n");
        return;
    }
    for (int i = index; i < pb->count - 1; i++) {
        pb->contacts[i] = pb->contacts[i + 1];
    }
    pb->count--;
    printf("Contact deleted, erased from the memory banks.\n");
}

void savePhoneBook(PhoneBook *pb) {
    FILE *file = fopen("phonebook.dat", "wb");
    if (file) {
        fwrite(pb, sizeof(PhoneBook), 1, file);
        fclose(file);
        printf("Phone book saved into the matrix.\n");
    } else {
        printf("Error saving to the matrix... Can't access the data stream.\n");
    }
}

void loadPhoneBook(PhoneBook *pb) {
    FILE *file = fopen("phonebook.dat", "rb");
    if (file) {
        fread(pb, sizeof(PhoneBook), 1, file);
        fclose(file);
        printf("Phone book data retrieved from the depths of the matrix.\n");
    } else {
        printf("No data found, walking through the empty streets...\n");
    }
}

int main() {
    PhoneBook myPhoneBook;
    initializePhoneBook(&myPhoneBook);

    loadPhoneBook(&myPhoneBook);

    int choice;
    char name[NAME_LENGTH], number[NUM_LENGTH], email[EMAIL_LENGTH], alias[NAME_LENGTH];
    char searchTerm[NAME_LENGTH];

    while (1) {
        printf("\nCyberpunk Phone Book Menu\n");
        printf("1. Add Contact\n");
        printf("2. List Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Save Phone Book\n");
        printf("6. Exit\n");
        printf("Choose an action: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter name: "); fgets(name, NAME_LENGTH, stdin); strtok(name, "\n");
                printf("Enter number: "); fgets(number, NUM_LENGTH, stdin); strtok(number, "\n");
                printf("Enter email: "); fgets(email, EMAIL_LENGTH, stdin); strtok(email, "\n");
                printf("Enter alias: "); fgets(alias, NAME_LENGTH, stdin); strtok(alias, "\n");
                addContact(&myPhoneBook, name, number, email, alias);
                break;
            case 2:
                listContacts(&myPhoneBook);
                break;
            case 3:
                printf("Enter search term: "); fgets(searchTerm, NAME_LENGTH, stdin); strtok(searchTerm, "\n");
                searchContact(&myPhoneBook, searchTerm);
                break;
            case 4:
                printf("Enter index to delete (1-%d): ", myPhoneBook.count); 
                int index;
                scanf("%d", &index);
                deleteContact(&myPhoneBook, index - 1);
                break;
            case 5:
                savePhoneBook(&myPhoneBook);
                break;
            case 6:
                printf("Shutting down the matrix.\n");
                exit(0);
            default:
                printf("Invalid choice, lost in the code.\n");
        }
    }

    return 0;
}