//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

Contact phone_book[MAX_CONTACTS];
int contact_count = 0;
pthread_mutex_t lock;

void* input_handler(void* arg);
void add_contact();
void display_contacts();
void search_contact();
void delete_contact();

int main() {
    pthread_t input_thread;
    pthread_mutex_init(&lock, NULL);
    
    // Create a separate thread for handling user input
    pthread_create(&input_thread, NULL, input_handler, NULL);

    // Main program loop for displaying phone book operations
    while (1) {
        pthread_mutex_lock(&lock);
        printf("\n1. Add Contact\n2. Display Contacts\n3. Search Contact\n4. Delete Contact\n5. Exit\n");
        pthread_mutex_unlock(&lock);
        sleep(1); // Prevent busy waiting
    }

    pthread_join(input_thread, NULL);
    pthread_mutex_destroy(&lock);
    return 0;
}

void* input_handler(void* arg) {
    while (1) {
        char choice[10];
        printf("Enter your choice: ");
        
        // Non-blocking input
        if (fgets(choice, sizeof(choice), stdin) != NULL) {
            pthread_mutex_lock(&lock);
            switch (atoi(choice)) {
                case 1:
                    add_contact();
                    break;
                case 2:
                    display_contacts();
                    break;
                case 3:
                    search_contact();
                    break;
                case 4:
                    delete_contact();
                    break;
                case 5:
                    printf("Exiting...\n");
                    exit(0);
                default:
                    printf("Invalid option. Please try again.\n");
            }
            pthread_mutex_unlock(&lock);
        }
        sleep(1); // Allow for further inputs
    }
    return NULL;
}

void add_contact() {
    if (contact_count >= MAX_CONTACTS) {
        printf("Phone book is full!\n");
        return;
    }
    printf("Enter name: ");
    fgets(phone_book[contact_count].name, NAME_LENGTH, stdin);
    phone_book[contact_count].name[strcspn(phone_book[contact_count].name, "\n")] = 0; // Remove newline

    printf("Enter phone number: ");
    fgets(phone_book[contact_count].phone, PHONE_LENGTH, stdin);
    phone_book[contact_count].phone[strcspn(phone_book[contact_count].phone, "\n")] = 0; // Remove newline

    contact_count++;
    printf("Contact added successfully!\n");
}

void display_contacts() {
    if (contact_count == 0) {
        printf("No contacts available.\n");
        return;
    }
    printf("Contacts:\n");
    for (int i = 0; i < contact_count; i++) {
        printf("%d. %s - %s\n", i + 1, phone_book[i].name, phone_book[i].phone);
    }
}

void search_contact() {
    char name[NAME_LENGTH];
    printf("Enter name to search: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    for (int i = 0; i < contact_count; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found: %s - %s\n", phone_book[i].name, phone_book[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void delete_contact() {
    char name[NAME_LENGTH];
    printf("Enter name to delete: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    for (int i = 0; i < contact_count; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Shift the contacts down to fill the gap
            for (int j = i; j < contact_count - 1; j++) {
                phone_book[j] = phone_book[j + 1];
            }
            contact_count--;
            printf("Contact deleted successfully!\n");
            return;
        }
    }
    printf("Contact not found.\n");
}