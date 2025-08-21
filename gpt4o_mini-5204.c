//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char email[NAME_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

// Function prototypes
void initializeList(MailingList *list);
void addMember(MailingList *list);
void removeMember(MailingList *list);
void displayMembers(MailingList *list);
void saveToFile(MailingList *list, const char *filename);
void loadFromFile(MailingList *list, const char *filename);
void clearBuffer();

int main() {
    MailingList list;
    initializeList(&list);
    loadFromFile(&list, "mailing_list.txt");

    int choice;
    do {
        printf("\nMailing List Manager\n");
        printf("1. Add Member\n");
        printf("2. Remove Member\n");
        printf("3. Display Members\n");
        printf("4. Save to File\n");
        printf("5. Load from File\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) {
            case 1:
                addMember(&list);
                break;
            case 2:
                removeMember(&list);
                break;
            case 3:
                displayMembers(&list);
                break;
            case 4:
                saveToFile(&list, "mailing_list.txt");
                break;
            case 5:
                loadFromFile(&list, "mailing_list.txt");
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void initializeList(MailingList *list) {
    list->count = 0;
}

void addMember(MailingList *list) {
    if (list->count >= MAX_MEMBERS) {
        printf("Mailing list is full. Cannot add more members.\n");
        return;
    }
    printf("Enter name: ");
    fgets(list->members[list->count].name, NAME_LENGTH, stdin);
    strtok(list->members[list->count].name, "\n"); // Remove newline

    printf("Enter email: ");
    fgets(list->members[list->count].email, NAME_LENGTH, stdin);
    strtok(list->members[list->count].email, "\n"); // Remove newline
    list->count++;
    printf("Member added successfully.\n");
}

void removeMember(MailingList *list) {
    char name[NAME_LENGTH];
    printf("Enter the name of the member to remove: ");
    fgets(name, NAME_LENGTH, stdin);
    strtok(name, "\n"); // Remove newline

    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].name, name) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->count--;
            printf("Member removed successfully.\n");
            return;
        }
    }
    printf("Member not found.\n");
}

void displayMembers(MailingList *list) {
    if (list->count == 0) {
        printf("No members in the mailing list.\n");
        return;
    }
    printf("Current Mailing List Members:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s (%s)\n", i + 1, list->members[i].name, list->members[i].email);
    }
}

void saveToFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s,%s\n", list->members[i].name, list->members[i].email);
    }
    fclose(file);
    printf("Mailing list saved to file successfully.\n");
}

void loadFromFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No previous mailing list found.\n");
        return;
    }
    
    list->count = 0;
    while (!feof(file) && list->count < MAX_MEMBERS) {
        fscanf(file, "%49[^,],%49[^\n]\n", list->members[list->count].name, list->members[list->count].email);
        list->count++;
    }
    
    fclose(file);
    printf("Mailing list loaded from file successfully.\n");
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}