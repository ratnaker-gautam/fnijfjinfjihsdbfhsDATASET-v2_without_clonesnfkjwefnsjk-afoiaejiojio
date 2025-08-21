//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_LENGTH 100

typedef struct {
    char emails[MAX_EMAILS][MAX_LENGTH];
    int count;
} MailingList;

void init_list(MailingList *list) {
    list->count = 0;
}

int add_email(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS) {
        strcpy(list->emails[list->count++], email);
        return 1; // Email added successfully
    }
    return 0; // List is full
}

int remove_email(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            return 1; // Email removed successfully
        }
    }
    return 0; // Email not found
}

void display_list(const MailingList *list) {
    printf("Mailing List (%d emails):\n", list->count);
    for (int i = 0; i < list->count; i++) {
        printf("%s\n", list->emails[i]);
    }
}

void save_list(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open file for writing");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    fclose(file);
    printf("Mailing list saved to %s\n", filename);
}

void load_list(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file for reading");
        return;
    }
    while (fgets(list->emails[list->count], MAX_LENGTH, file) && list->count < MAX_EMAILS) {
        list->emails[list->count][strcspn(list->emails[list->count], "\n")] = 0; // Remove newline
        list->count++;
    }
    fclose(file);
    printf("Mailing list loaded from %s\n", filename);
}

int main() {
    MailingList list;
    init_list(&list);
    char command[10];
    char email[MAX_LENGTH];
    char filename[MAX_LENGTH];

    printf("Welcome to the Mailing List Manager!\n");

    while (1) {
        printf("Enter command (add, remove, display, save, load, exit): ");
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            printf("Enter email to add: ");
            scanf("%s", email);
            if (add_email(&list, email)) {
                printf("Email added.\n");
            } else {
                printf("List is full! Cannot add more emails.\n");
            }
        } else if (strcmp(command, "remove") == 0) {
            printf("Enter email to remove: ");
            scanf("%s", email);
            if (remove_email(&list, email)) {
                printf("Email removed.\n");
            } else {
                printf("Email not found!\n");
            }
        } else if (strcmp(command, "display") == 0) {
            display_list(&list);
        } else if (strcmp(command, "save") == 0) {
            printf("Enter filename to save: ");
            scanf("%s", filename);
            save_list(&list, filename);
        } else if (strcmp(command, "load") == 0) {
            printf("Enter filename to load: ");
            scanf("%s", filename);
            load_list(&list, filename);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the program.\n");
            break;
        } else {
            printf("Unknown command!\n");
        }
    }

    return 0;
}