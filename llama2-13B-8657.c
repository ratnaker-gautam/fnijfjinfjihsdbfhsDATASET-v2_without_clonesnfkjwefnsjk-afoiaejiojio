//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 20

// Structure to store a person's name and phone number
typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} person;

// Function to read in a person's name and phone number
void read_person(person *p) {
    printf("Enter name: ");
    fgets(p->name, MAX_NAME_LEN, stdin);
    p->name[strcspn(p->name, "\n")] = '\0'; // Remove newline character

    printf("Enter phone number: ");
    fgets(p->phone, MAX_PHONE_LEN, stdin);
    p->phone[strcspn(p->phone, "\n")] = '\0'; // Remove newline character
}

// Function to print out the phone book
void print_phone_book(person *phone_book) {
    for (int i = 0; i < 10; i++) {
        printf("%d) %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone);
    }
}

// Function to search for a person in the phone book
int search_phone_book(person *phone_book, char *name) {
    for (int i = 0; i < 10; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i + 1; // Return the index of the person in the phone book
        }
    }
    return -1; // If not found, return -1
}

int main() {
    // Initialize the phone book with 10 empty slots
    person phone_book[10];
    for (int i = 0; i < 10; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone[0] = '\0';
    }

    // Read in 10 names and phone numbers
    for (int i = 0; i < 10; i++) {
        read_person(&phone_book[i]);
    }

    // Search for a person in the phone book
    int found = search_phone_book(phone_book, "John");
    if (found != -1) {
        printf("Found John at index %d\n", found);
    } else {
        printf("Not found\n");
    }

    // Print out the phone book
    print_phone_book(phone_book);

    return 0;
}