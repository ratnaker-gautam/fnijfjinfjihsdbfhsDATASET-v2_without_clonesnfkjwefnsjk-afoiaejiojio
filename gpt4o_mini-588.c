//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define NAME_SIZE 50
#define EMAIL_SIZE 100

typedef struct {
    char name[NAME_SIZE];
    char email[EMAIL_SIZE];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

void initializeList(MailingList* list) {
    list->count = 0;
}

void addMember(MailingList* list) {
    if (list->count >= MAX_MEMBERS) {
        printf("Mailing list is full! Can't add more members.\n");
        return;
    }

    Member newMember;
    printf("Enter name: ");
    fgets(newMember.name, NAME_SIZE, stdin);
    newMember.name[strcspn(newMember.name, "\n")] = 0; // Remove newline character

    printf("Enter email: ");
    fgets(newMember.email, EMAIL_SIZE, stdin);
    newMember.email[strcspn(newMember.email, "\n")] = 0; // Remove newline character

    list->members[list->count++] = newMember;
    printf("Successfully added %s <%s> to the mailing list.\n", newMember.name, newMember.email);
}

void viewMembers(const MailingList* list) {
    if (list->count == 0) {
        printf("No members in the mailing list!\n");
        return;
    }

    printf("Current Members of the Mailing List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s <%s>\n", i + 1, list->members[i].name, list->members[i].email);
    }
}

void removeMember(MailingList* list) {
    if (list->count == 0) {
        printf("No members to remove!\n");
        return;
    }

    int index;
    printf("Enter the member number to remove (1-%d): ", list->count);
    scanf("%d", &index);
    getchar(); // Clear the newline character from the buffer

    if (index < 1 || index > list->count) {
        printf("Invalid member number.\n");
        return;
    }

    for (int i = index - 1; i < list->count - 1; i++) {
        list->members[i] = list->members[i + 1];
    }
    list->count--;
    printf("Successfully removed member number %d.\n", index);
}

void saveToFile(const MailingList* list) {
    FILE* file = fopen("mailing_list.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s <%s>\n", list->members[i].name, list->members[i].email);
    }
    fclose(file);
    printf("Mailing list saved to mailing_list.txt\n");
}

void loadFromFile(MailingList* list) {
    FILE* file = fopen("mailing_list.txt", "r");
    if (!file) {
        printf("No mailing list file found. Starting a new one.\n");
        return;
    }

    while (fscanf(file, " %49[^(](<%99[^>]> ", list->members[list->count].name, list->members[list->count].email) == 2) {
        list->count++;
        if (list->count >= MAX_MEMBERS) {
            printf("Mailing list is full! Some members may not be loaded.\n");
            break;
        }
    }
    fclose(file);
    printf("Mailing list loaded with %d members.\n", list->count);
}

void displayMenu() {
    printf("====== Mailing List Manager ======\n");
    printf("1. Add Member\n");
    printf("2. View Members\n");
    printf("3. Remove Member\n");
    printf("4. Save to File\n");
    printf("5. Load from File\n");
    printf("6. Exit\n");
}

int main() {
    MailingList myList;
    initializeList(&myList);
    loadFromFile(&myList);

    int choice;
    do {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline character from the buffer

        switch (choice) {
            case 1:
                addMember(&myList);
                break;
            case 2:
                viewMembers(&myList);
                break;
            case 3:
                removeMember(&myList);
                break;
            case 4:
                saveToFile(&myList);
                break;
            case 5:
                loadFromFile(&myList);
                break;
            case 6:
                printf("Exiting Mailing List Manager. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}