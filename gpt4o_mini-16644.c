//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define MAX_EMAIL_LENGTH 255

typedef struct {
    char email[MAX_EMAIL_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

void addMember(MailingList *list, const char *email) {
    if (list->count < MAX_MEMBERS) {
        strncpy(list->members[list->count].email, email, MAX_EMAIL_LENGTH);
        list->members[list->count].email[MAX_EMAIL_LENGTH - 1] = '\0'; // Ensure null termination
        list->count++;
        printf("Added: %s\n", email);
    } else {
        printf("Mailing list is full! Cannot add: %s\n", email);
    }
}

void removeMember(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            // Shift members down to fill the gap
            for (int j = i; j < list->count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->count--;
            printf("Removed: %s\n", email);
            return;
        }
    }
    printf("Member %s not found!\n", email);
}

void displayMembers(const MailingList *list) {
    if (list->count == 0) {
        printf("Mailing list is empty.\n");
        return;
    }
    printf("Mailing List Members:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->members[i].email);
    }
}

void saveListToFile(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open file");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->members[i].email);
    }
    fclose(file);
    printf("Mailing list saved to %s\n", filename);
}

void loadListFromFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return;
    }
    char email[MAX_EMAIL_LENGTH];
    while (fgets(email, sizeof(email), file) && list->count < MAX_MEMBERS) {
        email[strcspn(email, "\n")] = 0; // Remove newline character
        addMember(list, email);
    }
    fclose(file);
    printf("Mailing list loaded from %s\n", filename);
}

void menu() {
    printf("Mailing List Manager\n");
    printf("1. Add Member\n");
    printf("2. Remove Member\n");
    printf("3. Display Members\n");
    printf("4. Save to File\n");
    printf("5. Load from File\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

int main() {
    MailingList list;
    initializeList(&list);
    int choice;
    char email[MAX_EMAIL_LENGTH];
    char filename[100];

    do {
        menu();
        scanf("%d", &choice);
        getchar(); // Clear newline after scanf

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                addMember(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                removeMember(&list, email);
                break;
            case 3:
                displayMembers(&list);
                break;
            case 4:
                printf("Enter filename to save: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                saveListToFile(&list, filename);
                break;
            case 5:
                printf("Enter filename to load: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                loadListFromFile(&list, filename);
                break;
            case 6:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid option. Try again.\n");
        }
    } while (choice != 6);

    return 0;
}