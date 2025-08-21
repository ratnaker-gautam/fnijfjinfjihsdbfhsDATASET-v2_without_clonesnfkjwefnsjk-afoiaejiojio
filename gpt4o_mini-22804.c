//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
    char list_name[MAX_NAME_LENGTH];
} MailingList;

void init_list(MailingList *list, const char *list_name) {
    list->count = 0;
    strncpy(list->list_name, list_name, MAX_NAME_LENGTH);
}

int add_member(MailingList *list, const char *name, const char *email) {
    if (list->count >= MAX_MEMBERS) {
        printf("Mailing list is full. Cannot add more members.\n");
        return 0;
    }
    
    strncpy(list->members[list->count].name, name, MAX_NAME_LENGTH);
    strncpy(list->members[list->count].email, email, MAX_EMAIL_LENGTH);
    list->count++;
    
    printf("Member added: %s <%s>\n", name, email);
    return 1;
}

int remove_member(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            printf("Removing member: %s <%s>\n", list->members[i].name, email);
            // Shift the members down one position
            for (int j = i; j < list->count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->count--;
            return 1;
        }
    }

    printf("Member with email %s not found.\n", email);
    return 0;
}

void display_members(const MailingList *list) {
    printf("Mailing List: %s\n", list->list_name);
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s <%s>\n", i + 1, list->members[i].name, list->members[i].email);
    }
}

void clear_list(MailingList *list) {
    list->count = 0;
    printf("Mailing list '%s' cleared.\n", list->list_name);
}

void save_list_to_file(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    
    fprintf(file, "Mailing List: %s\n", list->list_name);
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s, %s\n", list->members[i].name, list->members[i].email);
    }
    
    fclose(file);
    printf("Mailing list saved to %s\n", filename);
}

void load_list_from_file(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    
    char line[200];
    if (fgets(line, sizeof(line), file) != NULL) {
        sscanf(line, "Mailing List: %[^\n]", list->list_name);
    }
    
    while (fgets(line, sizeof(line), file) != NULL && list->count < MAX_MEMBERS) {
        char name[MAX_NAME_LENGTH];
        char email[MAX_EMAIL_LENGTH];
        sscanf(line, "%[^,], %[^\n]", name, email);

        add_member(list, name, email);
    }
    
    fclose(file);
    printf("Mailing list loaded from %s\n", filename);
}

int main() {
    MailingList list;
    init_list(&list, "My Mailing List");

    int choice;
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char filename[100];

    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add Member\n");
        printf("2. Remove Member\n");
        printf("3. Display Members\n");
        printf("4. Clear List\n");
        printf("5. Save List to File\n");
        printf("6. Load List from File\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter name: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // remove newline

                printf("Enter email: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // remove newline

                add_member(&list, name, email);
                break;

            case 2:
                printf("Enter email to remove: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // remove newline

                remove_member(&list, email);
                break;

            case 3:
                display_members(&list);
                break;

            case 4:
                clear_list(&list);
                break;

            case 5:
                printf("Enter filename to save: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // remove newline
                save_list_to_file(&list, filename);
                break;

            case 6:
                printf("Enter filename to load: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // remove newline
                load_list_from_file(&list, filename);
                break;
                
            case 7:
                printf("Exiting...\n");
                exit(0);
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}