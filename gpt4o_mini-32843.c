//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int member_count;
} MailingList;

void initialize_list(MailingList *list) {
    list->member_count = 0;
}

void add_member(MailingList *list, const char *name, const char *email) {
    if (list->member_count < MAX_MEMBERS) {
        strncpy(list->members[list->member_count].name, name, MAX_NAME_LENGTH);
        strncpy(list->members[list->member_count].email, email, MAX_EMAIL_LENGTH);
        list->member_count++;
        printf("Survivor %s added to the list.\n", name);
    } else {
        printf("The sanctuary is full! Cannot add more survivors.\n");
    }
}

void remove_member(MailingList *list, const char *email) {
    int found = 0;
    for (int i = 0; i < list->member_count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            found = 1;
            for (int j = i; j < list->member_count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->member_count--;
            printf("Survivor with email %s removed from the list.\n", email);
            break;
        }
    }
    if (!found) {
        printf("No survivor found with email %s.\n", email);
    }
}

void display_members(const MailingList *list) {
    if (list->member_count == 0) {
        printf("The list is empty. No survivors to report.\n");
        return;
    }
    printf("List of Survivors:\n");
    for (int i = 0; i < list->member_count; i++) {
        printf("Name: %s, Email: %s\n", list->members[i].name, list->members[i].email);
    }
}

void save_list(const MailingList *list) {
    FILE *file = fopen("survivors_list.txt", "w");
    if (!file) {
        perror("Unable to open file to save survivors");
        return;
    }
    for (int i = 0; i < list->member_count; i++) {
        fprintf(file, "%s,%s\n", list->members[i].name, list->members[i].email);
    }
    fclose(file);
    printf("Survivors list saved to 'survivors_list.txt'.\n");
}

void load_list(MailingList *list) {
    FILE *file = fopen("survivors_list.txt", "r");
    if (!file) {
        printf("No survivors list found. Starting a new one.\n");
        return;
    }
    while (fscanf(file, "%49[^,],%99[^\n]\n", list->members[list->member_count].name, list->members[list->member_count].email) != EOF) {
        list->member_count++;
        if (list->member_count >= MAX_MEMBERS) break;
    }
    fclose(file);
    printf("Survivors list loaded successfully. Found %d survivors.\n", list->member_count);
}

int main() {
    MailingList list;
    initialize_list(&list);
    load_list(&list);

    int choice;
    char name[MAX_NAME_LENGTH], email[MAX_EMAIL_LENGTH];
    
    while (1) {
        printf("\n=== Post-Apocalyptic Survivors Mailing List ===\n");
        printf("1. Add Survivor\n");
        printf("2. Remove Survivor\n");
        printf("3. Display Survivors\n");
        printf("4. Save Survivors to File\n");
        printf("5. Exit\n");
        printf("Choose your action: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter Survivor Name: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // remove newline
                printf("Enter Survivor Email: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // remove newline
                add_member(&list, name, email);
                break;
            case 2:
                printf("Enter Email of Survivor to Remove: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // remove newline
                remove_member(&list, email);
                break;
            case 3:
                display_members(&list);
                break;
            case 4:
                save_list(&list);
                break;
            case 5:
                save_list(&list);
                printf("Leaving this world... Take care of the survivors.\n");
                exit(0);
            default:
                printf("Invalid choice. Choose again.\n");
        }
    }

    return 0;
}