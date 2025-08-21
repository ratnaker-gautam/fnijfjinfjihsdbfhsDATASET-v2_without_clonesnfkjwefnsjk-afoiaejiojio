//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/mman.h>

#define PHONE_BOOK_SIZE 1024
#define NAME_MAX_LEN 256
#define PHONE_MAX_LEN 32

struct phone_book {
    char *names[PHONE_BOOK_SIZE];
    char *phones[PHONE_BOOK_SIZE];
};

void init_phone_book(struct phone_book *pb) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        pb->names[i] = malloc(NAME_MAX_LEN);
        pb->phones[i] = malloc(PHONE_MAX_LEN);
    }
}

void add_contact(struct phone_book *pb, char *name, char *phone) {
    int i = find_empty_slot(pb);
    if (i == -1) {
        printf("Phone book is full, cannot add any more contacts\n");
        return;
    }
    strcpy(pb->names[i], name);
    strcpy(pb->phones[i], phone);
}

int find_empty_slot(struct phone_book *pb) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (pb->names[i] == NULL) {
            return i;
        }
    }
    return -1;
}

void print_contacts(struct phone_book *pb) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (pb->names[i] != NULL) {
            printf("%s: %s\n", pb->names[i], pb->phones[i]);
        }
    }
}

int main() {
    struct phone_book pb;
    init_phone_book(&pb);

    add_contact(&pb, "John Doe", "555-1234");
    add_contact(&pb, "Jane Doe", "555-5678");
    add_contact(&pb, "Bob Smith", "555-9012");

    print_contacts(&pb);

    return 0;
}