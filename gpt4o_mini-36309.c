//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define NAME_LENGTH 50
#define EMAIL_LENGTH 100

typedef struct {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

int addSubscriber(MailingList *list, const char *name, const char *email) {
    if (list->count >= MAX_SUBSCRIBERS) {
        printf("Error: Mailing list is full.\n");
        return -1;
    }
    strncpy(list->subscribers[list->count].name, name, NAME_LENGTH);
    strncpy(list->subscribers[list->count].email, email, EMAIL_LENGTH);
    list->count++;
    printf("Subscriber added: %s <%s>\n", name, email);
    return 0;
}

void removeSubscriber(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            printf("Removing subscriber: %s <%s>\n", list->subscribers[i].name, email);
            for (int j = i; j < list->count - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->count--;
            return;
        }
    }
    printf("Subscriber with email %s not found.\n", email);
}

void displaySubscribers(const MailingList *list) {
    printf("Current Subscribers (%d):\n", list->count);
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s <%s>\n", i + 1, list->subscribers[i].name, list->subscribers[i].email);
    }
}

void saveSubscribersToFile(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s,%s\n", list->subscribers[i].name, list->subscribers[i].email);
    }
    fclose(file);
    printf("Subscribers saved to %s\n", filename);
}

void loadSubscribersFromFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file for reading.\n");
        return;
    }
    char line[EMAIL_LENGTH + NAME_LENGTH + 2]; // Extra space for comma and null terminator
    while (fgets(line, sizeof(line), file) && list->count < MAX_SUBSCRIBERS) {
        char *name = strtok(line, ",");
        char *email = strtok(NULL, ",");
        if (email) {
            email[strcspn(email, "\n")] = '\0'; // Remove newline character
            addSubscriber(list, name, email);
        }
    }
    fclose(file);
    printf("Subscribers loaded from %s\n", filename);
}

void showMenu() {
    printf("\nMailing List Manager\n");
    printf("1. Add Subscriber\n");
    printf("2. Remove Subscriber\n");
    printf("3. Display Subscribers\n");
    printf("4. Save Subscribers\n");
    printf("5. Load Subscribers\n");
    printf("6. Exit\n");
}

int main() {
    MailingList list;
    initializeList(&list);

    int choice;
    char name[NAME_LENGTH], email[EMAIL_LENGTH];
    const char *filename = "subscribers.txt";

    while (1) {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                printf("Enter name: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline character
                
                printf("Enter email: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = '\0'; // Remove newline character

                addSubscriber(&list, name, email);
                break;
                
            case 2:
                printf("Enter email to remove: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = '\0'; // Remove newline character
                removeSubscriber(&list, email);
                break;
                
            case 3:
                displaySubscribers(&list);
                break;
                
            case 4:
                saveSubscribersToFile(&list, filename);
                break;
                
            case 5:
                loadSubscribersFromFile(&list, filename);
                break;

            case 6:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}