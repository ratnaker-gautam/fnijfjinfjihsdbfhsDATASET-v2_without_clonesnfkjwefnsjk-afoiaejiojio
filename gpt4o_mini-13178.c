//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: accurate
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

void addMember(MailingList *list) {
    if (list->count >= MAX_MEMBERS) {
        printf("Mailing list is full. Cannot add more members.\n");
        return;
    }

    Member newMember;
    printf("Enter member's name: ");
    fgets(newMember.name, NAME_LENGTH, stdin);
    newMember.name[strcspn(newMember.name, "\n")] = 0;  // Remove newline

    printf("Enter member's email: ");
    fgets(newMember.email, EMAIL_LENGTH, stdin);
    newMember.email[strcspn(newMember.email, "\n")] = 0;  // Remove newline

    list->members[list->count] = newMember;
    list->count++;
    printf("Member added: %s <%s>\n", newMember.name, newMember.email);
}

void displayMembers(const MailingList *list) {
    if (list->count == 0) {
        printf("No members in the mailing list.\n");
        return;
    }

    printf("\nMailing List Members:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s <%s>\n", i + 1, list->members[i].name, list->members[i].email);
    }
}

void removeMember(MailingList *list) {
    if (list->count == 0) {
        printf("No members in the mailing list to remove.\n");
        return;
    }

    int index;
    printf("Enter the index of the member to remove (1 to %d): ", list->count);
    scanf("%d", &index);
    getchar();  // Clear the newline character from the input buffer

    if (index < 1 || index > list->count) {
        printf("Invalid index!\n");
        return;
    }

    // Shift members down to fill the gap
    for (int i = index - 1; i < list->count - 1; i++) {
        list->members[i] = list->members[i + 1];
    }
    list->count--;
    printf("Member removed.\n");
}

void saveListToFile(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s,%s\n", list->members[i].name, list->members[i].email);
    }

    fclose(file);
    printf("Mailing list saved to %s.\n", filename);
}

void loadListFromFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        return;
    }

    list->count = 0;
    while (fscanf(file, "%49[^,],%99[^\n]\n", list->members[list->count].name, list->members[list->count].email) == 2) {
        list->count++;
        if (list->count >= MAX_MEMBERS) break;
    }

    fclose(file);
    printf("Mailing list loaded from %s with %d members.\n", filename, list->count);
}

int main() {
    MailingList mailingList = { .count = 0 };
    int choice;

    do {
        printf("\nMailing List Manager\n");
        printf("1. Add Member\n");
        printf("2. Display Members\n");
        printf("3. Remove Member\n");
        printf("4. Save List to File\n");
        printf("5. Load List from File\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // Clear newline after choice input

        switch (choice) {
            case 1:
                addMember(&mailingList);
                break;
            case 2:
                displayMembers(&mailingList);
                break;
            case 3:
                removeMember(&mailingList);
                break;
            case 4:
                saveListToFile(&mailingList, "mailing_list.txt");
                break;
            case 5:
                loadListFromFile(&mailingList, "mailing_list.txt");
                break;
            case 6:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}