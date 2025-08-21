//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define PHONE_BOOK_SIZE 1000
#define MAX_NAME_LEN 256
#define MAX_PHONE_LEN 32

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} phone_entry_t;

phone_entry_t phone_book[PHONE_BOOK_SIZE];
int phone_book_size = 0;

void add_phone(phone_entry_t *entry) {
    if (phone_book_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full! (%d/%d)\n", phone_book_size, PHONE_BOOK_SIZE);
        return;
    }

    strcpy(phone_book[phone_book_size].name, entry->name);
    strcpy(phone_book[phone_book_size].phone, entry->phone);
    phone_book_size++;

    printf("Added phone entry: %s (%s)\n", entry->name, entry->phone);
}

phone_entry_t *find_phone(char *name) {
    int i;
    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(name, phone_book[i].name) == 0) {
            return &phone_book[i];
        }
    }

    return NULL;
}

void delete_phone(char *name) {
    int i;
    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(name, phone_book[i].name) == 0) {
            memset(phone_book[i].name, 0, MAX_NAME_LEN);
            memset(phone_book[i].phone, 0, MAX_PHONE_LEN);
            phone_book_size--;
            break;
        }
    }
}

int main() {
    int i, j;
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];

    srand(time(NULL));

    for (i = 0; i < 100; i++) {
        printf("Add phone entry: ");
        fgets(name, MAX_NAME_LEN, stdin);
        printf("Add phone number: ");
        fgets(phone, MAX_PHONE_LEN, stdin);

        add_phone(&phone_book[i]);
    }

    for (i = 0; i < 100; i++) {
        printf("Phone entry %d: %s (%s)\n", i, phone_book[i].name, phone_book[i].phone);
    }

    for (i = 0; i < 100; i++) {
        char *name = "Alice";
        char *phone = "555-1234";
        phone_entry_t *entry = find_phone(name);
        if (entry != NULL) {
            delete_phone(name);
            printf("Deleted phone entry: %s (%s)\n", name, phone);
        } else {
            printf("Phone entry not found: %s (%s)\n", name, phone);
        }
    }

    return 0;
}