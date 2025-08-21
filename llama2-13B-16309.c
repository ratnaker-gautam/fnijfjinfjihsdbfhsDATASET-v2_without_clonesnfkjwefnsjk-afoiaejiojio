//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: asynchronous
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <pthread.h>
#include <semaphore.h>

#define PHONE_BOOK_SIZE 1000
#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 20

typedef struct phone_book {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
sem_t sem;

void initialize_phone_book() {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book_array[i].name[0] = '\0';
        phone_book_array[i].phone_number[0] = '\0';
    }
}

void add_to_phone_book(const char* name, const char* phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book_array[i].name, name) == 0) {
            strcpy(phone_book_array[i].phone_number, phone_number);
            return;
        }
    }
    printf("Error: Name not found in phone book\n");
}

void search_phone_book(const char* name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book_array[i].name, name) == 0) {
            printf("Name found: %s\n", name);
            printf("Phone number: %s\n", phone_book_array[i].phone_number);
            return;
        }
    }
    printf("Error: Name not found in phone book\n");
}

void* thread_add_to_phone_book(void* arg) {
    const char* name = (const char*)arg;
    const char* phone_number = "1234567890";
    add_to_phone_book(name, phone_number);
    return NULL;
}

void* thread_search_phone_book(void* arg) {
    const char* name = (const char*)arg;
    search_phone_book(name);
    return NULL;
}

int main() {
    initialize_phone_book();

    pthread_t add_thread;
    pthread_create(&add_thread, NULL, thread_add_to_phone_book, "Add to phone book");

    pthread_t search_thread;
    pthread_create(&search_thread, NULL, thread_search_phone_book, "Search phone book");

    pthread_join(add_thread, NULL);
    pthread_join(search_thread, NULL);

    return 0;
}