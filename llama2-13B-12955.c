//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define NAME_MAX_LEN 20
#define PHONE_MAX_LEN 20

struct phone_book {
    char *names[PHONE_BOOK_SIZE];
    char *phones[PHONE_BOOK_SIZE];
};

int main() {
    struct phone_book phone_book;
    int i, j;
    char name[NAME_MAX_LEN];
    char phone[PHONE_MAX_LEN];

    // Initialize phone book
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book.names[i] = (char *)malloc(NAME_MAX_LEN * sizeof(char));
        phone_book.phones[i] = (char *)malloc(PHONE_MAX_LEN * sizeof(char));
    }

    // Read names and phones from user
    printf("Enter names and phones of your contacts:\n");
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("Name: ");
        fgets(name, NAME_MAX_LEN, stdin);
        printf("Phone: ");
        fgets(phone, PHONE_MAX_LEN, stdin);
        strcpy(phone_book.names[i], name);
        strcpy(phone_book.phones[i], phone);
    }

    // Add, delete, and search functions
    void add_contact(char *name, char *phone) {
        int i = 0;
        while (i < PHONE_BOOK_SIZE && strcmp(phone_book.names[i], name) != 0) {
            i++;
        }
        if (i == PHONE_BOOK_SIZE) {
            printf("Error: Phone book is full. Please delete some contacts first.\n");
            return 1;
        }
        strcpy(phone_book.names[i], name);
        strcpy(phone_book.phones[i], phone);
    }

    void delete_contact(int index) {
        if (index < 0 || index >= PHONE_BOOK_SIZE) {
            printf("Error: Invalid index.\n");
            return 1;
        }
        strcpy(phone_book.names[index], "");
        strcpy(phone_book.phones[index], "");
    }

    int search_contact(char *name) {
        int i = 0;
        while (i < PHONE_BOOK_SIZE && strcmp(phone_book.names[i], name) != 0) {
            i++;
        }
        if (i == PHONE_BOOK_SIZE) {
            return -1;
        }
        return i;
    }

    // Demonstrate functions
    printf("Phone book: \n");
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s %s\n", i + 1, phone_book.names[i], phone_book.phones[i]);
    }

    // Add and delete contacts
    add_contact("John", "555-1234");
    add_contact("Jane", "555-5678");
    delete_contact(0);
    search_contact("Jane");

    // Free memory
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        free(phone_book.names[i]);
        free(phone_book.phones[i]);
    }

    return 0;
}