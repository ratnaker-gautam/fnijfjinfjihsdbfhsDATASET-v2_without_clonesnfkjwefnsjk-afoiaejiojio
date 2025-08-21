//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define MAX_EMAIL_LENGTH 256

typedef struct {
    char email[MAX_EMAIL_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

void init_list(MailingList *list) {
    list->count = 0;
}

int add_member(MailingList *list, const char *email) {
    if (list->count >= MAX_MEMBERS) {
        printf("Error: Mailing list is full!\n");
        return -1;
    }
    strncpy(list->members[list->count].email, email, MAX_EMAIL_LENGTH);
    list->count++;
    return 0;
}

int remove_member(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                list->members[j] = list->members[j + 1]; // Shift members left
            }
            list->count--;
            return 0; // Member removed successfully
        }
    }
    printf("Error: Member with email %s not found!\n", email);
    return -1; // Member not found
}

void display_members(const MailingList *list) {
    if (list->count == 0) {
        printf("The mailing list is currently empty.\n");
        return;
    }
    printf("Mailing List Members:\n");
    for (int i = 0; i < list->count; i++) {
        printf(" - %s\n", list->members[i].email);
    }
}

void save_list(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file for writing");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->members[i].email);
    }
    fclose(file);
    printf("Mailing list saved to %s\n", filename);
}

void load_list(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file for reading");
        return;
    }
    char email[MAX_EMAIL_LENGTH];
    while (fgets(email, sizeof(email), file) && list->count < MAX_MEMBERS) {
        email[strcspn(email, "\n")] = 0; // Remove newline character
        add_member(list, email);
    }
    fclose(file);
    printf("Mailing list loaded from %s\n", filename);
}

void show_menu() {
    printf("\nMailing List Manager\n");
    printf("1. Add member\n");
    printf("2. Remove member\n");
    printf("3. Display members\n");
    printf("4. Save list to file\n");
    printf("5. Load list from file\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

int main() {
    MailingList list;
    init_list(&list);

    int choice;
    char email[MAX_EMAIL_LENGTH];
    char filename[50];

    while (1) {
        show_menu();
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                add_member(&list, email);
                break;

            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                remove_member(&list, email);
                break;

            case 3:
                display_members(&list);
                break;

            case 4:
                printf("Enter filename to save: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                save_list(&list, filename);
                break;

            case 5:
                printf("Enter filename to load: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                load_list(&list, filename);
                break;

            case 6:
                printf("Exiting the program.\n");
                return 0;

            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}