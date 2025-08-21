//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: relaxed
// A charming C Phone Book, brimming with delight!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our cherished phone book, a haven for connections
typedef struct Entry {
    char name[50];
    char number[20];
} Entry;

// A cozy array of entries, ready to embrace our contacts
Entry phoneBook[100];

// A welcoming greeting, setting the stage for our adventure
void greet() {
    printf("\nWelcome to your C Phone Book, where connections bloom!\n");
    printf("Let's embark on a delightful journey of managing your precious contacts.\n\n");
}

// A graceful method to add a new contact to our cherished phone book
void addContact(char* name, char* number) {
    // Politely check if our phone book is generously hospitable
    if (phoneBook[99].name[0] != '\0') {
        printf("My dear friend, our phone book is currently filled to the brim.\n");
        printf("Kindly consider removing a contact to make room for this new friendship.\n");
        return;
    }

    // Seek the first vacant spot in our phone book
    int i;
    for (i = 0; i < 100; i++) {
        if (phoneBook[i].name[0] == '\0') {
            break;
        }
    }

    // Gracefully place the new contact in its rightful place
    strcpy(phoneBook[i].name, name);
    strcpy(phoneBook[i].number, number);

    // Express our gratitude for the new connection
    printf("Hurrah! %s's contact has been lovingly added to your phone book.\n", name);
}

// A thoughtful method to search for a contact by name
void searchByName(char* name) {
    // Embark on a delightful search through our phone book
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            // Eureka! We've found the contact
            printf("Aha! %s's number is %s.\n", name, phoneBook[i].number);
            return;
        }
    }

    // Express our sincere regret if the contact is not found
    printf("My apologies, but %s's contact could not be found in your phone book.\n", name);
}

// A helpful method to display all the cherished contacts in our phone book
void displayAll() {
    printf("\nBehold! Your precious phone book, a tapestry of connections:\n\n");

    // Traverse the phone book, showcasing each contact
    int i;
    for (i = 0; i < 100; i++) {
        if (phoneBook[i].name[0] != '\0') {
            printf("%s - %s\n", phoneBook[i].name, phoneBook[i].number);
        }
    }
    printf("\n");
}

// A delightful way to remove a contact from our phone book
void removeContact(char* name) {
    // Politely check if the contact exists in our phone book
    int i;
    int contactFound = 0;
    for (i = 0; i < 100; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            contactFound = 1;
            break;
        }
    }

    // Gracefully remove the contact from our phone book
    if (contactFound) {
        strcpy(phoneBook[i].name, "");
        strcpy(phoneBook[i].number, "");
        printf("With a heavy heart, %s's contact has been removed from your phone book.\n", name);
    } else {
        printf("My apologies, but %s's contact could not be found in your phone book.\n", name);
    }
}

// Our whimsical main function, the maestro of our phone book symphony
int main() {
    // A warm greeting to set the tone for our delightful journey
    greet();

    // A never-ending loop of phone book magic
    while (1) {
        // Present our users with a bouquet of choices
        printf("\nChoose your adventure:\n");
        printf("1. Add a twinkling star to your phone book (Add Contact)\n");
        printf("2. Seek the wisdom of a contact (Search by Name)\n");
        printf("3. Display the constellations in your phone book (Display All)\n");
        printf("4. Farewell a cherished contact (Remove Contact)\n");
        printf("5. Exit our enchanting phone book\n");

        // Allow our users to make their choice
        int choice;
        scanf("%d", &choice);

        // Process the user's choice with unparalleled grace
        switch (choice) {
            case 1:
                char name[50], number[20];
                printf("Enter the name of the sparkling star: ");
                scanf("%s", name);
                printf("Enter their dazzling number: ");
                scanf("%s", number);
                addContact(name, number);
                break;
            case 2:
                char searchName[50];
                printf("Seek the light of which star: ");
                scanf("%s", searchName);
                searchByName(searchName);
                break;
            case 3:
                displayAll();
                break;
            case 4:
                char removeName[50];
                printf("Bid farewell to which star: ");
                scanf("%s", removeName);
                removeContact(removeName);
                break;
            case 5:
                printf("Farewell, dear friend! May your phone book forever shine brightly.\n");
                return 0;
            default:
                printf("Oh dear! Your choice has bewildered us. Kindly choose from the options above.\n");
                break;
        }
    }

    return 0;
}