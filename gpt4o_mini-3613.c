//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100
#define NAME_LENGTH 50
#define EMAIL_LENGTH 100

// Struct to hold subscriber information
typedef struct {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
} Subscriber;

// Struct to hold the mailing list
typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
} MailingList;

// Function declarations
void initializeList(MailingList *list);
void addSubscriber(MailingList *list);
void removeSubscriber(MailingList *list);
void displaySubscribers(MailingList *list);
void saveSubscribers(MailingList *list);
void loadSubscribers(MailingList *list);

int main() {
    MailingList mailingList;
    initializeList(&mailingList);
    
    loadSubscribers(&mailingList);
    
    int choice;
    do {
        printf("\n--- Mailing List Manager ---\n");
        printf("1. Add Subscriber\n");
        printf("2. Remove Subscriber\n");
        printf("3. Display Subscribers\n");
        printf("4. Save Subscribers\n");
        printf("5. Load Subscribers\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // clear the input buffer

        switch (choice) {
            case 1:
                addSubscriber(&mailingList);
                break;
            case 2:
                removeSubscriber(&mailingList);
                break;
            case 3:
                displaySubscribers(&mailingList);
                break;
            case 4:
                saveSubscribers(&mailingList);
                break;
            case 5:
                loadSubscribers(&mailingList);
                break;
            case 6:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void initializeList(MailingList *list) {
    list->count = 0;
}

void addSubscriber(MailingList *list) {
    if (list->count >= MAX_SUBSCRIBERS) {
        printf("Subscriber list is full. Cannot add more subscribers.\n");
        return;
    }
    
    printf("Enter name: ");
    fgets(list->subscribers[list->count].name, NAME_LENGTH, stdin);
    strtok(list->subscribers[list->count].name, "\n"); // Remove newline

    printf("Enter email: ");
    fgets(list->subscribers[list->count].email, EMAIL_LENGTH, stdin);
    strtok(list->subscribers[list->count].email, "\n"); // Remove newline
    
    list->count++;
    printf("Subscriber added successfully.\n");
}

void removeSubscriber(MailingList *list) {
    if (list->count == 0) {
        printf("No subscribers to remove.\n");
        return;
    }
    
    char email[EMAIL_LENGTH];
    printf("Enter email of subscriber to remove: ");
    fgets(email, EMAIL_LENGTH, stdin);
    strtok(email, "\n"); // Remove newline

    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            // Shift subscribers down to fill the gap
            for (int j = i; j < list->count - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->count--;
            printf("Subscriber removed successfully.\n");
            return;
        }
    }
    printf("Subscriber not found.\n");
}

void displaySubscribers(MailingList *list) {
    if (list->count == 0) {
        printf("No subscribers to display.\n");
        return;
    }
    
    printf("\nSubscribers List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s - %s\n", i + 1, list->subscribers[i].name, list->subscribers[i].email);
    }
}

void saveSubscribers(MailingList *list) {
    FILE *file = fopen("subscribers.txt", "w");
    if (!file) {
        printf("Could not open file for writing.\n");
        return;
    }
    
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s,%s\n", list->subscribers[i].name, list->subscribers[i].email);
    }
    fclose(file);
    printf("Subscribers saved successfully.\n");
}

void loadSubscribers(MailingList *list) {
    FILE *file = fopen("subscribers.txt", "r");
    if (!file) {
        printf("No previous subscribers found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%99[^\n]\n", list->subscribers[list->count].name, list->subscribers[list->count].email) != EOF) {
        list->count++;
        if (list->count >= MAX_SUBSCRIBERS) {
            printf("Max subscribers reached. Some data may not be loaded.\n");
            break;
        }
    }
    fclose(file);
    printf("Subscribers loaded successfully.\n");
}