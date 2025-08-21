//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 255

typedef struct {
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
} MailingList;

void initializeMailingList(MailingList *list) {
    list->count = 0;
}

int addSubscriber(MailingList *list, const char *email) {
    if (list->count >= MAX_SUBSCRIBERS) {
        printf("Error: Mailing list is full.\n");
        return -1;
    }
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            printf("Error: Subscriber already exists.\n");
            return -1;
        }
    }
    strcpy(list->subscribers[list->count].email, email);
    list->count++;
    printf("Subscriber added: %s\n", email);
    return 0;
}

int removeSubscriber(MailingList *list, const char *email) {
    int found = 0;
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            found = 1;
            for (int j = i; j < list->count - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->count--;
            printf("Subscriber removed: %s\n", email);
            break;
        }
    }
    if (!found) {
        printf("Error: Subscriber not found.\n");
        return -1;
    }
    return 0;
}

void displaySubscribers(const MailingList *list) {
    if (list->count == 0) {
        printf("No subscribers in the mailing list.\n");
        return;
    }
    printf("Current Subscribers:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->subscribers[i].email);
    }
}

void saveSubscribersToFile(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error: Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->subscribers[i].email);
    }
    fclose(file);
    printf("Subscribers saved to %s\n", filename);
}

void loadSubscribersFromFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file for reading.\n");
        return;
    }
    char email[MAX_EMAIL_LENGTH];
    while (fgets(email, sizeof(email), file) && list->count < MAX_SUBSCRIBERS) {
        email[strcspn(email, "\n")] = 0; // Remove trailing newline
        addSubscriber(list, email);
    }
    fclose(file);
}

void menu() {
    printf("\nMailing List Manager\n");
    printf("1. Add Subscriber\n");
    printf("2. Remove Subscriber\n");
    printf("3. Display Subscribers\n");
    printf("4. Save Subscribers to File\n");
    printf("5. Load Subscribers from File\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

int main() {
    MailingList mailingList;
    initializeMailingList(&mailingList);
    char filename[MAX_EMAIL_LENGTH] = "subscribers.txt";
    int choice;
    char email[MAX_EMAIL_LENGTH];

    while (1) {
        menu();
        scanf("%d", &choice);
        getchar(); // consume newline character

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove trailing newline
                addSubscriber(&mailingList, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove trailing newline
                removeSubscriber(&mailingList, email);
                break;
            case 3:
                displaySubscribers(&mailingList);
                break;
            case 4:
                saveSubscribersToFile(&mailingList, filename);
                break;
            case 5:
                loadSubscribersFromFile(&mailingList, filename);
                break;
            case 0:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}