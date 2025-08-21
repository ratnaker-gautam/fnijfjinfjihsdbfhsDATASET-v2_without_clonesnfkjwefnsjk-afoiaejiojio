//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define BOOK_SIZE 1000
#define PAGE_SIZE 100

typedef struct {
    char name[50];
    char address[100];
    char phoneNumber[20];
} contact;

contact book[BOOK_SIZE];
int top = 0;

void insert(contact *newContact) {
    if (top == BOOK_SIZE) {
        printf("Sorry, the phone book is full! Please delete some entries first.\n");
        return;
    }

    strcpy(book[top].name, newContact->name);
    strcpy(book[top].address, newContact->address);
    strcpy(book[top].phoneNumber, newContact->phoneNumber);
    top++;
}

void delete(int index) {
    if (index < 0 || index >= BOOK_SIZE) {
        printf("Sorry, invalid index! Please try again.\n");
        return;
    }

    strcpy(book[index].name, "");
    strcpy(book[index].address, "");
    strcpy(book[index].phoneNumber, "");
}

void search(char *name) {
    int i;
    for (i = 0; i < BOOK_SIZE; i++) {
        if (strcmp(book[i].name, name) == 0) {
            printf("Found: %s %s %s\n", book[i].name, book[i].address, book[i].phoneNumber);
            return;
        }
    }

    printf("Not found...\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < BOOK_SIZE; i++) {
        contact newContact;
        newContact.name[0] = 'A' + (rand() % 26);
        newContact.address[0] = 'a' + (rand() % 26);
        newContact.phoneNumber[0] = '0' + (rand() % 10);
        insert(&newContact);
    }

    char searchName[50];
    printf("Search: ");
    fgets(searchName, 50, stdin);
    search(searchName);

    return 0;
}