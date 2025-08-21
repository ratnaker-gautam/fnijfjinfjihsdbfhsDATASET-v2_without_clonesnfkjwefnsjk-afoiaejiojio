//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: happy
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_NUM_LENGTH 10

struct PhoneBookEntry {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_NUM_LENGTH];
};

struct PhoneBookEntry phoneBook[100];

int main() {
    printf("Welcome to the Happy Phone Book!\n");

    // Ask user for name and phone number
    printf("Enter name: ");
    fgets(phoneBook[0].name, sizeof(phoneBook[0].name), stdin);
    phoneBook[0].name[strcspn(phoneBook[0].name, "\n")] = '\0';
    printf("Enter phone number: ");
    fgets(phoneBook[0].phone, sizeof(phoneBook[0].phone), stdin);
    phoneBook[0].phone[strcspn(phoneBook[0].phone, "\n")] = '\0';

    // Add entry to phone book
    printf("Entry added successfully!\n");

    // Print phone book entries
    printf("Phone Book Entries:\n");
    for (int i = 0; i < 100; i++) {
        if (strlen(phoneBook[i].name) > 0) {
            printf("Name: %s\n", phoneBook[i].name);
            printf("Phone: %s\n", phoneBook[i].phone);
        }
    }

    // Ask user for another entry
    printf("Would you like to add another entry? (Y/N): ");
    char input[2];
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    if (input[0] == 'Y') {
        printf("Enter name: ");
        fgets(phoneBook[0].name, sizeof(phoneBook[0].name), stdin);
        phoneBook[0].name[strcspn(phoneBook[0].name, "\n")] = '\0';
        printf("Enter phone number: ");
        fgets(phoneBook[0].phone, sizeof(phoneBook[0].phone), stdin);
        phoneBook[0].phone[strcspn(phoneBook[0].phone, "\n")] = '\0';
        printf("Entry added successfully!\n");
    } else {
        printf("Thank you for using the Happy Phone Book!\n");
    }

    return 0;
}