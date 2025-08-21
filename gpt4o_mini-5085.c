//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define EMAIL_LENGTH 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

int addMember(MailingList *list, const char *name, const char *email) {
    if (list->count >= MAX_MEMBERS) {
        printf("Mailing list is full, cannot add more members.\n");
        return -1;
    }
    
    strcpy(list->members[list->count].name, name);
    strcpy(list->members[list->count].email, email);
    list->count++;
    
    printf("Added member: %s <%s>\n", name, email);
    return 0;
}

int removeMember(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            printf("Removing member: %s <%s>\n", list->members[i].name, list->members[i].email);
            for (int j = i; j < list->count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->count--;
            return 0;
        }
    }
    printf("Member with email %s does not exist.\n", email);
    return -1;
}

void displayMembers(MailingList *list) {
    if (list->count == 0) {
        printf("No members in the mailing list.\n");
        return;
    }
    
    printf("Mailing List Members:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s <%s>\n", i + 1, list->members[i].name, list->members[i].email);
    }
}

void saveListToFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open file for writing");
        return;
    }

    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s;%s\n", list->members[i].name, list->members[i].email);
    }

    fclose(file);
    printf("Mailing list saved to %s\n", filename);
}

void loadListFromFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file for reading");
        return;
    }

    char line[EMAIL_LENGTH + NAME_LENGTH + 2]; // Account for ";" and newline
    while (fgets(line, sizeof(line), file) && list->count < MAX_MEMBERS) {
        char *name = strtok(line, ";");
        char *email = strtok(NULL, ";");
        if (name && email) {
            email[strcspn(email, "\n")] = 0; // Remove newline
            addMember(list, name, email);
        }
    }

    fclose(file);
    printf("Mailing list loaded from %s\n", filename);
}

int main(void) {
    MailingList myList;
    initializeList(&myList);

    int choice;
    char name[NAME_LENGTH], email[EMAIL_LENGTH], filename[100];

    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add Member\n");
        printf("2. Remove Member\n");
        printf("3. Display Members\n");
        printf("4. Save to File\n");
        printf("5. Load from File\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline

        switch (choice) {
            case 1:
                printf("Enter name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline

                printf("Enter email: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline

                addMember(&myList, name, email);
                break;
            case 2:
                printf("Enter email of the member to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                removeMember(&myList, email);
                break;
            case 3:
                displayMembers(&myList);
                break;
            case 4:
                printf("Enter filename to save: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                saveListToFile(&myList, filename);
                break;
            case 5:
                printf("Enter filename to load: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                loadListFromFile(&myList, filename);
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}