//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: sophisticated
#include <stdio.h>

// Define structure for phone book entry
struct phonebook_entry {
    char name[50];
    char number[15];
    char address[100];
};

// Define phone book array
struct phonebook_entry phoneBook[100];

int main() {
    // Initialize phone book array
    int i;
    for (i = 0; i < 100; i++) {
        strcpy(phoneBook[i].name, "");
        strcpy(phoneBook[i].number, "");
        strcpy(phoneBook[i].address, "");
    }

    // Menu function
    int option;
    do {
        printf("\nPhone Book Menu:\n");
        printf("1. Add new entry\n");
        printf("2. Search for entry\n");
        printf("3. Delete entry\n");
        printf("4. Display entire phone book\n");
        printf("5. Exit\n");

        printf("\nEnter your option: ");
        scanf("%d", &option);

        switch (option) {
            case 1: // Add new entry
                addEntry();
                break;
            case 2: // Search for entry
                searchEntry();
                break;
            case 3: // Delete entry
                deleteEntry();
                break;
            case 4: // Display entire phone book
                displayPhoneBook();
                break;
            case 5: // Exit
                exit(0);
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (option!= 5);

    return 0;
}

// Function to add a new entry to the phone book
void addEntry() {
    int i;
    for (i = 0; i < 100; i++) {
        if (strlen(phoneBook[i].name) == 0) {
            printf("Enter name: ");
            fgets(phoneBook[i].name, sizeof(phoneBook[i].name), stdin);
            printf("Enter phone number: ");
            fgets(phoneBook[i].number, sizeof(phoneBook[i].number), stdin);
            printf("Enter address: ");
            fgets(phoneBook[i].address, sizeof(phoneBook[i].address), stdin);
            break;
        }
    }
}

// Function to search for an entry in the phone book
void searchEntry() {
    int i;
    char name[50], number[15], address[100];

    printf("Enter name: ");
    fgets(name, sizeof(name), stdin);
    printf("Enter phone number: ");
    fgets(number, sizeof(number), stdin);
    printf("Enter address: ");
    fgets(address, sizeof(address), stdin);

    for (i = 0; i < 100; i++) {
        if (strcmp(name, phoneBook[i].name) == 0 && strcmp(number, phoneBook[i].number) == 0 && strcmp(address, phoneBook[i].address) == 0) {
            printf("Found entry!\n");
            printf("Name: %s\n", phoneBook[i].name);
            printf("Phone number: %s\n", phoneBook[i].number);
            printf("Address: %s\n", phoneBook[i].address);
        }
    }
}

// Function to delete an entry from the phone book
void deleteEntry() {
    int i;
    char name[50], number[15], address[100];

    printf("Enter name: ");
    fgets(name, sizeof(name), stdin);
    printf("Enter phone number: ");
    fgets(number, sizeof(number), stdin);
    printf("Enter address: ");
    fgets(address, sizeof(address), stdin);

    for (i = 0; i < 100; i++) {
        if (strcmp(name, phoneBook[i].name) == 0 && strcmp(number, phoneBook[i].number) == 0 && strcmp(address, phoneBook[i].address) == 0) {
            printf("Entry deleted!\n");
            strcpy(phoneBook[i].name, "");
            strcpy(phoneBook[i].number, "");
            strcpy(phoneBook[i].address, "");
            break;
        }
    }
}

// Function to display the entire phone book
void displayPhoneBook() {
    int i;
    printf("\nPhone Book:\n");
    for (i = 0; i < 100; i++) {
        if (strlen(phoneBook[i].name)!= 0) {
            printf("Name: %s\n", phoneBook[i].name);
            printf("Phone number: %s\n", phoneBook[i].number);
            printf("Address: %s\n", phoneBook[i].address);
        }
    }
}