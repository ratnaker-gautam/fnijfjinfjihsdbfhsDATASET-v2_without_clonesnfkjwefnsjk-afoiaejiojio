//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_CONTACT 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_numbers;
    int numbers[MAX_NUMBERS_PER_CONTACT];
} Contact;

int main() {
    int choice, num_contacts = 0;
    Contact contacts[100];
    
    // Initialize contacts array with empty contacts
    for (int i = 0; i < 100; i++) {
        strcpy(contacts[i].name, "");
        contacts[i].num_numbers = 0;
    }
    
    while (1) {
        printf("\nPhone Book Menu:\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Display Contacts\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter name of contact: ");
                scanf("%s", contacts[num_contacts].name);
                printf("Enter number 1: ");
                scanf("%d", &contacts[num_contacts].numbers[0]);
                printf("Enter number 2: ");
                scanf("%d", &contacts[num_contacts].numbers[1]);
                printf("Enter number 3: ");
                scanf("%d", &contacts[num_contacts].numbers[2]);
                contacts[num_contacts].num_numbers = 3;
                num_contacts++;
                break;
            case 2:
                printf("Enter name of contact to search: ");
                scanf("%s", contacts[0].name);
                int found = 0;
                for (int i = 0; i < num_contacts; i++) {
                    if (strcmp(contacts[i].name, contacts[0].name) == 0) {
                        printf("Name found!\n");
                        printf("Numbers:\n");
                        for (int j = 0; j < contacts[i].num_numbers; j++) {
                            printf("%d\n", contacts[i].numbers[j]);
                        }
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("Name not found.\n");
                }
                break;
            case 3:
                printf("Displaying contacts:\n");
                for (int i = 0; i < num_contacts; i++) {
                    printf("%s - ", contacts[i].name);
                    for (int j = 0; j < contacts[i].num_numbers; j++) {
                        printf("%d ", contacts[i].numbers[j]);
                    }
                    printf("\n");
                }
                break;
            case 4:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    
    return 0;
}