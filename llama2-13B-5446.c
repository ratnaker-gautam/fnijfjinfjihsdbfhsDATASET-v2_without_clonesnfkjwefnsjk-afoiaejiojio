//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define PHONE_BOOK_SIZE 1000
#define PHONE_NUMBER_LEN 20
#define NAME_LEN 50

struct phone_book {
    char *names[PHONE_BOOK_SIZE];
    char *phone_numbers[PHONE_BOOK_SIZE][PHONE_NUMBER_LEN];
};

void init_phone_book(struct phone_book *pb) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        pb->names[i] = malloc(NAME_LEN);
        pb->phone_numbers[i][PHONE_NUMBER_LEN] = malloc(PHONE_NUMBER_LEN);
    }
}

void add_phone(struct phone_book *pb, const char *name, const char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(pb->names[i], name) == 0) {
            strcpy(pb->phone_numbers[i], phone_number);
            return;
        }
    }
    printf("Error: Name not found in phone book.\n");
}

void print_phone_book(struct phone_book *pb) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%s: %s\n", pb->names[i], pb->phone_numbers[i]);
    }
}

int main() {
    struct phone_book pb;
    init_phone_book(&pb);

    add_phone(&pb, "John Doe", "555-1234");
    add_phone(&pb, "Jane Doe", "555-5678");
    add_phone(&pb, "Bob Smith", "555-9012");

    print_phone_book(&pb);

    return 0;
}