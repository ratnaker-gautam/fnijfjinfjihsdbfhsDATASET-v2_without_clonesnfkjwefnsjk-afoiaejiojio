//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_EMAIL_LENGTH 256
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} User;

typedef struct {
    User *users[MAX_USERS];
    int count;
} MailingList;

void initializeMailingList(MailingList *list) {
    list->count = 0;
    for (int i = 0; i < MAX_USERS; i++) {
        list->users[i] = NULL;
    }
}

void addUser(MailingList *list, const char *name, const char *email) {
    if (list->count >= MAX_USERS) {
        printf("Mailing list is full. Cannot add more users.\n");
        return;
    }

    User *newUser = (User *)malloc(sizeof(User));
    if (newUser == NULL) {
        printf("Error allocating memory for new user.\n");
        return;
    }

    strncpy(newUser->name, name, MAX_NAME_LENGTH);
    strncpy(newUser->email, email, MAX_EMAIL_LENGTH);
    list->users[list->count++] = newUser;

    printf("User %s <%s> added successfully!\n", newUser->name, newUser->email);
}

void removeUser(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->users[i]->email, email) == 0) {
            free(list->users[i]);

            // Shift remaining users down
            for (int j = i; j < list->count - 1; j++) {
                list->users[j] = list->users[j + 1];
            }
            list->users[list->count - 1] = NULL;
            list->count--;

            printf("User with email %s removed successfully!\n", email);
            return;
        }
    }
    printf("No user with email %s found.\n", email);
}

void displayUsers(const MailingList *list) {
    if (list->count == 0) {
        printf("The mailing list is empty.\n");
        return;
    }

    printf("Current users in the mailing list:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s <%s>\n", i + 1, list->users[i]->name, list->users[i]->email);
    }
}

void cleanUp(MailingList *list) {
    for (int i = 0; i < list->count; i++) {
        free(list->users[i]);
    }
    list->count = 0;
}

int main() {
    MailingList list;
    initializeMailingList(&list);

    int choice;
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];

    do {
        printf("\n--- Mailing List Manager ---\n");
        printf("1. Add User\n");
        printf("2. Remove User\n");
        printf("3. Display Users\n");
        printf("4. Exit\n");
        printf("Please select an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character after number input

        switch (choice) {
            case 1:
                printf("Enter user's name: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                printf("Enter user's email: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                addUser(&list, name, email);
                break;
            case 2:
                printf("Enter email of user to remove: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                removeUser(&list, email);
                break;
            case 3:
                displayUsers(&list);
                break;
            case 4:
                printf("Exiting the Mailing List Manager. Goodbye!\n");
                cleanUp(&list);
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}