//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100

typedef struct phone_entry {
    char name[50];
    char number[20];
} phone_entry_t;

phone_entry_t phone_book[PHONE_BOOK_SIZE];
int num_entries = 0;

void add_entry(char *name, char *number) {
    if (num_entries < PHONE_BOOK_SIZE) {
        strcpy(phone_book[num_entries].name, name);
        strcpy(phone_book[num_entries].number, number);
        num_entries++;
    } else {
        printf("Phone book is full! cannot add more entries.\n");
    }
}

void print_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].number);
    }
}

int main() {
    srand(time(NULL));

    // Add some random entries to the phone book
    for (int i = 0; i < 10; i++) {
        char name[50];
        char number[20];
        int rand_num = rand() % 10;

        switch (rand_num) {
            case 0:
                strcpy(name, "John Doe");
                strcpy(number, "555-1234");
                break;
            case 1:
                strcpy(name, "Jane Doe");
                strcpy(number, "555-5678");
                break;
            case 2:
                strcpy(name, "Bob Smith");
                strcpy(number, "555-9012");
                break;
            default:
                strcpy(name, "Random Name");
                strcpy(number, "555-rand");
                break;
        }

        add_entry(name, number);
    }

    print_entries();

    return 0;
}