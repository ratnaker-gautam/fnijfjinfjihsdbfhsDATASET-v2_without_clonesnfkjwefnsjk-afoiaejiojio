//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256

typedef struct {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} MailingList;

void initMailingList(MailingList *list) {
    list->count = 0;
}

int addEmail(MailingList *list, const char *email) {
    if (list->count >= MAX_EMAILS) {
        printf("Mailing list is full! Cannot add more emails.\n");
        return -1;
    }
    strncpy(list->emails[list->count++], email, EMAIL_LENGTH);
    return 0;
}

int removeEmail(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strncpy(list->emails[j], list->emails[j + 1], EMAIL_LENGTH);
            }
            list->count--;
            return 0;
        }
    }
    printf("Email not found in the list.\n");
    return -1;
}

void displayEmails(const MailingList *list) {
    printf("Current mailing list:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%s\n", list->emails[i]);
    }
}

void saveMailingList(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    fclose(file);
    printf("Mailing list saved to %s\n", filename);
}

void loadMailingList(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file for reading.\n");
        return;
    }
    char line[EMAIL_LENGTH];
    while (fgets(line, sizeof(line), file) && list->count < MAX_EMAILS) {
        line[strcspn(line, "\n")] = 0; // Remove newline character
        addEmail(list, line);
    }
    fclose(file);
    printf("Mailing list loaded from %s\n", filename);
}

void showHelp() {
    printf("Mailing List Manager\n");
    printf("Commands:\n");
    printf("1. add [email]: Add an email to the mailing list\n");
    printf("2. remove [email]: Remove an email from the mailing list\n");
    printf("3. display: Display all emails in the mailing list\n");
    printf("4. save [filename]: Save the mailing list to a file\n");
    printf("5. load [filename]: Load the mailing list from a file\n");
    printf("6. help: Show this help message\n");
    printf("7. exit: Exit the program\n");
}

int main() {
    MailingList list;
    initMailingList(&list);

    char command[512];
    char email[EMAIL_LENGTH];
    
    showHelp();

    while (1) {
        printf("\nEnter a command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character
        
        if (sscanf(command, "add %s", email) == 1) {
            addEmail(&list, email);
        } else if (sscanf(command, "remove %s", email) == 1) {
            removeEmail(&list, email);
        } else if (strcmp(command, "display") == 0) {
            displayEmails(&list);
        } else if (sscanf(command, "save %s", email) == 1) {
            saveMailingList(&list, email);
        } else if (sscanf(command, "load %s", email) == 1) {
            loadMailingList(&list, email);
        } else if (strcmp(command, "help") == 0) {
            showHelp();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program.\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for a list of commands.\n");
        }
    }
    return 0;
}