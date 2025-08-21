//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 100
#define FILENAME "subscribers.txt"

typedef struct {
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
} MailingList;

void load_subscribers(MailingList *list) {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        printf("No existing subscriber list found, starting fresh.\n");
        list->count = 0;
        return;
    }

    list->count = 0;
    while (fgets(list->subscribers[list->count].email, sizeof(list->subscribers[list->count].email), file) && 
           list->count < MAX_SUBSCRIBERS) {
        list->subscribers[list->count].email[strcspn(list->subscribers[list->count].email, "\n")] = 0; // Remove newline
        list->count++;
    }
    fclose(file);
}

void save_subscribers(MailingList *list) {
    FILE *file = fopen(FILENAME, "w");
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->subscribers[i].email);
    }
    fclose(file);
}

void add_subscriber(MailingList *list) {
    if (list->count >= MAX_SUBSCRIBERS) {
        printf("Subscriber list is full!\n");
        return;
    }

    printf("Enter email to subscribe: ");
    char email[MAX_EMAIL_LENGTH];
    scanf("%s", email);

    strcpy(list->subscribers[list->count].email, email);
    list->count++;
    printf("Added %s to the mailing list.\n", email);
    save_subscribers(list);
}

void remove_subscriber(MailingList *list) {
    if (list->count == 0) {
        printf("Mailing list is empty!\n");
        return;
    }

    printf("Enter email to unsubscribe: ");
    char email[MAX_EMAIL_LENGTH];
    scanf("%s", email);

    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            printf("Removed %s from the mailing list.\n", email);
            for (int j = i; j < list->count - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->count--;
            save_subscribers(list);
            return;
        }
    }
    printf("%s not found in the mailing list.\n", email);
}

void display_subscribers(MailingList *list) {
    if (list->count == 0) {
        printf("Mailing list is empty!\n");
        return;
    }

    printf("Current Subscribers:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->subscribers[i].email);
    }
}

int main() {
    MailingList mailingList;
    mailingList.count = 0;
    
    load_subscribers(&mailingList);

    int choice;
    do {
        printf("\n--- Mailing List Manager ---\n");
        printf("1. Add Subscriber\n");
        printf("2. Remove Subscriber\n");
        printf("3. Display Subscribers\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_subscriber(&mailingList);
                break;
            case 2:
                remove_subscriber(&mailingList);
                break;
            case 3:
                display_subscribers(&mailingList);
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}