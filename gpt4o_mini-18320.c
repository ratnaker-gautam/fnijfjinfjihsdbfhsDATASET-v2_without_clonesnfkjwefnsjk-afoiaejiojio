//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: interoperable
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
    int member_count;
} MailingList;

// Function prototypes
void initialize_list(MailingList *list);
int add_member(MailingList *list, const char *name, const char *email);
void display_members(const MailingList *list);
int remove_member(MailingList *list, const char *email);
void save_list(const MailingList *list, const char *filename);
void load_list(MailingList *list, const char *filename);

int main() {
    MailingList list;
    initialize_list(&list);
    
    int choice;
    char name[NAME_LENGTH], email[NAME_LENGTH];
    
    do {
        printf("Mailing List Manager\n");
        printf("1. Add Member\n");
        printf("2. Display Members\n");
        printf("3. Remove Member\n");
        printf("4. Save List\n");
        printf("5. Load List\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter name: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                
                printf("Enter email: ");
                fgets(email, NAME_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character

                if (add_member(&list, name, email)) {
                    printf("Member added!\n");
                } else {
                    printf("Unable to add member, list may be full.\n");
                }
                break;

            case 2:
                display_members(&list);
                break;

            case 3:
                printf("Enter email of member to remove: ");
                fgets(email, NAME_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character

                if (remove_member(&list, email)) {
                    printf("Member removed!\n");
                } else {
                    printf("Member not found.\n");
                }
                break;

            case 4:
                save_list(&list, "mailing_list.txt");
                printf("Mailing list saved to 'mailing_list.txt'.\n");
                break;

            case 5:
                load_list(&list, "mailing_list.txt");
                printf("Mailing list loaded from 'mailing_list.txt'.\n");
                break;

            case 0:
                printf("Exiting.\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

void initialize_list(MailingList *list) {
    list->member_count = 0;
}

int add_member(MailingList *list, const char *name, const char *email) {
    if (list->member_count >= MAX_MEMBERS) return 0; // List is full
    strcpy(list->members[list->member_count].name, name);
    strcpy(list->members[list->member_count].email, email);
    list->member_count++;
    return 1; // Successfully added
}

void display_members(const MailingList *list) {
    if (list->member_count == 0) {
        printf("No members in the mailing list.\n");
        return;
    }
    printf("Mailing List Members:\n");
    for (int i = 0; i < list->member_count; i++) {
        printf("Name: %s, Email: %s\n", list->members[i].name, list->members[i].email);
    }
}

int remove_member(MailingList *list, const char *email) {
    for (int i = 0; i < list->member_count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            // Shift members to fill the gap
            for (int j = i; j < list->member_count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->member_count--;
            return 1; // Successfully removed
        }
    }
    return 0; // Member not found
}

void save_list(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        return;
    }
    for (int i = 0; i < list->member_count; i++) {
        fprintf(file, "%s,%s\n", list->members[i].name, list->members[i].email);
    }
    fclose(file);
}

void load_list(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file for reading");
        return;
    }
    char line[NAME_LENGTH * 2];
    while (fgets(line, sizeof(line), file) && list->member_count < MAX_MEMBERS) {
        char *comma = strchr(line, ',');
        if (comma) {
            *comma = '\0'; // Split name and email
            strcpy(list->members[list->member_count].name, line);
            strcpy(list->members[list->member_count].email, comma + 1);
            list->members[list->member_count].email[strcspn(list->members[list->member_count].email, "\n")] = 0; // Remove newline
            list->member_count++;
        }
    }
    fclose(file);
}