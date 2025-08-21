//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100

typedef struct phone_book {
    char name[50];
    char number[20];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int phone_book_count = 0;

void add_phone(char *name, char *number) {
    phone_book_count++;
    if (phone_book_count == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Please delete some entries before adding more.\n");
        return;
    }
    strcpy(phone_book_array[phone_book_count].name, name);
    strcpy(phone_book_array[phone_book_count].number, number);
}

void print_phone_book() {
    int i;
    for (i = 0; i < phone_book_count; i++) {
        printf("%d. %s %s\n", i + 1, phone_book_array[i].name, phone_book_array[i].number);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char name[50];
        char number[20];
        int len;

        len = rand() % 50 + 1;
        for (int j = 0; j < len; j++) {
            name[j] = 'a' + rand() % 26;
        }
        name[len] = '\0';

        len = rand() % 20 + 1;
        for (int j = 0; j < len; j++) {
            number[j] = '0' + rand() % 10;
        }
        number[len] = '\0';

        add_phone(name, number);
    }

    print_phone_book();

    return 0;
}