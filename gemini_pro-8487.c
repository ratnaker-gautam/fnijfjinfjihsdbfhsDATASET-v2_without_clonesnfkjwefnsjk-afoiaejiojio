//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

// Define the maximum number of contacts in the phone book
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct contact {
    char name[50];
    char phone_number[20];
} contact;

// Define the phone book as an array of contacts
contact phone_book[MAX_CONTACTS];

// Define the mutex lock for the phone book
pthread_mutex_t phone_book_lock;

// Define the condition variable for the phone book
pthread_cond_t phone_book_cond;

// Define the thread function that will add a contact to the phone book
void *add_contact(void *arg) {
    // Get the contact information from the argument
    contact *new_contact = (contact *)arg;

    // Acquire the lock for the phone book
    pthread_mutex_lock(&phone_book_lock);

    // Add the contact to the phone book
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (phone_book[i].name[0] == '\0') {
            phone_book[i] = *new_contact;
            break;
        }
    }

    // Signal the condition variable to wake up the main thread
    pthread_cond_signal(&phone_book_cond);

    // Release the lock for the phone book
    pthread_mutex_unlock(&phone_book_lock);

    return NULL;
}

// Define the thread function that will search for a contact in the phone book
void *search_contact(void *arg) {
    // Get the contact name from the argument
    char *name = (char *)arg;

    // Acquire the lock for the phone book
    pthread_mutex_lock(&phone_book_lock);

    // Search for the contact in the phone book
    int found = 0;
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Contact found: %s (%s)\n", phone_book[i].name, phone_book[i].phone_number);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Contact not found: %s\n", name);
    }

    // Release the lock for the phone book
    pthread_mutex_unlock(&phone_book_lock);

    return NULL;
}

// Define the main function
int main() {
    // Initialize the mutex lock and condition variable
    pthread_mutex_init(&phone_book_lock, NULL);
    pthread_cond_init(&phone_book_cond, NULL);

    // Create a thread to add a contact to the phone book
    contact new_contact = {"John Doe", "123-456-7890"};
    pthread_t add_contact_thread;
    pthread_create(&add_contact_thread, NULL, add_contact, &new_contact);

    // Wait for the add contact thread to finish
    pthread_join(add_contact_thread, NULL);

    // Create a thread to search for a contact in the phone book
    char *name = "John Doe";
    pthread_t search_contact_thread;
    pthread_create(&search_contact_thread, NULL, search_contact, name);

    // Wait for the search contact thread to finish
    pthread_join(search_contact_thread, NULL);

    // Destroy the mutex lock and condition variable
    pthread_mutex_destroy(&phone_book_lock);
    pthread_cond_destroy(&phone_book_cond);

    return 0;
}