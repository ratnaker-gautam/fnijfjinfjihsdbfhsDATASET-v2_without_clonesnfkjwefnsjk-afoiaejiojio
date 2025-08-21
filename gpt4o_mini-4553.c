//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define NAME_LENGTH 50
#define EMAIL_LENGTH 100

typedef struct {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

void initMailingList(MailingList* list) {
    list->count = 0;
}

void addMember(MailingList* list, const char* name, const char* email) {
    if (list->count >= MAX_MEMBERS) {
        printf("Mailing list is already full!\n");
        return;
    }
    strcpy(list->members[list->count].name, name);
    strcpy(list->members[list->count].email, email);
    list->count++;
    printf("Added: %s <%s>\n", name, email);
}

void displayMembers(const MailingList* list) {
    printf("\n--- Mailing List Members ---\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s <%s>\n", i + 1, list->members[i].name, list->members[i].email);
    }
    printf("---------------------------\n");
}

void removeMember(MailingList* list, const char* email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            // Shift members to fill the gap
            for (int j = i; j < list->count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->count--;
            printf("Removed: %s <%s>\n", list->members[i].name, email);
            return;
        }
    }
    printf("Member with email %s not found!\n", email);
}

void sendMessage(const MailingList* list, const char* message) {
    printf("\n--- Sending message to Mailing List ---\n");
    for (int i = 0; i < list->count; i++) {
        printf("To: %s <%s>\n", list->members[i].name, list->members[i].email);
        printf("Message: %s\n", message);
        printf("Sent successfully!\n");
    }
    printf("---------------------------------------\n");
}

void displayMenu() {
    printf("\n--- Mailing List Manager ---\n");
    printf("1. Add Member\n");
    printf("2. Display Members\n");
    printf("3. Remove Member\n");
    printf("4. Send Message\n");
    printf("5. Exit\n");
    printf("---------------------------\n");
}

int main() {
    MailingList list;
    initMailingList(&list);

    while (1) {
        displayMenu();
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character left by scanf

        if (choice == 1) {
            char name[NAME_LENGTH], email[EMAIL_LENGTH];
            printf("Enter name: ");
            fgets(name, NAME_LENGTH, stdin);
            name[strcspn(name, "\n")] = '\0'; // Remove newline
            printf("Enter email: ");
            fgets(email, EMAIL_LENGTH, stdin);
            email[strcspn(email, "\n")] = '\0'; // Remove newline
            addMember(&list, name, email);
        } else if (choice == 2) {
            displayMembers(&list);
        } else if (choice == 3) {
            char email[EMAIL_LENGTH];
            printf("Enter email of member to remove: ");
            fgets(email, EMAIL_LENGTH, stdin);
            email[strcspn(email, "\n")] = '\0'; // Remove newline
            removeMember(&list, email);
        } else if (choice == 4) {
            char message[256];
            printf("Enter your message: ");
            fgets(message, 256, stdin);
            message[strcspn(message, "\n")] = '\0'; // Remove newline
            sendMessage(&list, message);
        } else if (choice == 5) {
            printf("Exiting the Mailing List Manager. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}