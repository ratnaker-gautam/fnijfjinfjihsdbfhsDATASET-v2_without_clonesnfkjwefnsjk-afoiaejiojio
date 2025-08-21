//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char email[NAME_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
} MailingList;

// Function prototypes
void addSubscriber(MailingList *list);
void removeSubscriber(MailingList *list);
void viewSubscribers(MailingList *list);
void searchSubscriber(MailingList *list);
void displayMenu();

int main() {
    MailingList mailingList;
    mailingList.count = 0;
    int choice;
    
    while (1) {
        displayMenu();
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline from buffer
        
        switch (choice) {
            case 1:
                addSubscriber(&mailingList);
                break;
            case 2:
                removeSubscriber(&mailingList);
                break;
            case 3:
                viewSubscribers(&mailingList);
                break;
            case 4:
                searchSubscriber(&mailingList);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please enter a number between 1 and 5.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n=== Mailing List Manager ===\n");
    printf("1. Add Subscriber\n");
    printf("2. Remove Subscriber\n");
    printf("3. View Subscribers\n");
    printf("4. Search Subscriber\n");
    printf("5. Exit\n");
}

void addSubscriber(MailingList *list) {
    if (list->count >= MAX_SUBSCRIBERS) {
        printf("Mailing list is full! Cannot add more subscribers.\n");
        return;
    }
    printf("Enter name: ");
    fgets(list->subscribers[list->count].name, NAME_LENGTH, stdin);
    list->subscribers[list->count].name[strcspn(list->subscribers[list->count].name, "\n")] = '\0'; // Remove newline
    
    printf("Enter email: ");
    fgets(list->subscribers[list->count].email, NAME_LENGTH, stdin);
    list->subscribers[list->count].email[strcspn(list->subscribers[list->count].email, "\n")] = '\0'; // Remove newline

    list->count++;
    printf("Subscriber added successfully!\n");
}

void removeSubscriber(MailingList *list) {
    char email[NAME_LENGTH];
    printf("Enter the email of the subscriber to remove: ");
    fgets(email, NAME_LENGTH, stdin);
    email[strcspn(email, "\n")] = '\0'; // Remove newline

    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            // Shift the remaining subscribers down
            for (int j = i; j < list->count - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->count--;
            printf("Subscriber removed successfully!\n");
            return;
        }
    }
    printf("Subscriber not found!\n");
}

void viewSubscribers(MailingList *list) {
    if (list->count == 0) {
        printf("No subscribers in the mailing list.\n");
        return;
    }

    printf("\n=== Subscriber List ===\n");
    for (int i = 0; i < list->count; i++) {
        printf("Name: %s, Email: %s\n", list->subscribers[i].name, list->subscribers[i].email);
    }
}

void searchSubscriber(MailingList *list) {
    char email[NAME_LENGTH];
    printf("Enter the email of the subscriber to search for: ");
    fgets(email, NAME_LENGTH, stdin);
    email[strcspn(email, "\n")] = '\0'; // Remove newline

    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            printf("Subscriber found! Name: %s, Email: %s\n", list->subscribers[i].name, list->subscribers[i].email);
            return;
        }
    }
    printf("Subscriber not found!\n");
}