//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define PHONE_BOOK_SIZE 1000

struct phone_book {
    char *names[PHONE_BOOK_SIZE];
    char *numbers[PHONE_BOOK_SIZE];
};

void init_phone_book(struct phone_book *pb) {
    int i;

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        pb->names[i] = malloc(50);
        pb->numbers[i] = malloc(20);
    }
}

void add_contact(struct phone_book *pb, const char *name, const char *number) {
    int i;

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(pb->names[i], name) == 0) {
            break;
        }
    }

    if (i == PHONE_BOOK_SIZE) {
        printf("Contact already exists in the phone book\n");
        return;
    }

    strcpy(pb->names[i], name);
    strcpy(pb->numbers[i], number);
}

void search_contact(struct phone_book *pb, const char *name) {
    int i;

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(pb->names[i], name) == 0) {
            printf("Found contact: %s %s\n", pb->names[i], pb->numbers[i]);
            return;
        }
    }

    printf("Contact not found in the phone book\n");
}

void remove_contact(struct phone_book *pb, const char *name) {
    int i;

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(pb->names[i], name) == 0) {
            break;
        }
    }

    if (i == PHONE_BOOK_SIZE) {
        printf("Contact does not exist in the phone book\n");
        return;
    }

    memset(pb->names[i], 0, 50);
    memset(pb->numbers[i], 0, 20);
}

void* search_thread(void *arg) {
    struct phone_book *pb = arg;
    char name[50];

    while (1) {
        printf("Enter name to search: ");
        fgets(name, 50, stdin);
        search_contact(pb, name);
    }

    return NULL;
}

void* add_thread(void *arg) {
    struct phone_book *pb = arg;
    char name[50];
    char number[20];

    while (1) {
        printf("Enter name and number: ");
        fgets(name, 50, stdin);
        add_contact(pb, name, number);
    }

    return NULL;
}

void* remove_thread(void *arg) {
    struct phone_book *pb = arg;
    char name[50];

    while (1) {
        printf("Enter name to remove: ");
        fgets(name, 50, stdin);
        remove_contact(pb, name);
    }

    return NULL;
}

int main() {
    struct phone_book phone_book;
    pthread_t search_thread, add_thread, remove_thread;

    init_phone_book(&phone_book);

    pthread_create(&search_thread, NULL, search_thread, &phone_book);
    pthread_create(&add_thread, NULL, add_thread, &phone_book);
    pthread_create(&remove_thread, NULL, remove_thread, &phone_book);

    pthread_join(search_thread, NULL);
    pthread_join(add_thread, NULL);
    pthread_join(remove_thread, NULL);

    return 0;
}