//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_LIST_SIZE 1000
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_LIST_SIZE];
    int count;
    pthread_mutex_t lock;
} MailingList;

void init_mailing_list(MailingList* list) {
    pthread_mutex_init(&list->lock, NULL);
    list->count = 0;
}

void add_subscriber(MailingList* list, const char* name, const char* email) {
    pthread_mutex_lock(&list->lock);
    if (list->count < MAX_LIST_SIZE) {
        strcpy(list->subscribers[list->count].name, name);
        strcpy(list->subscribers[list->count].email, email);
        list->count++;
    }
    pthread_mutex_unlock(&list->lock);
}

void remove_subscriber(MailingList* list, const char* email) {
    pthread_mutex_lock(&list->lock);
    int i;
    for (i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->subscribers[j].email, list->subscribers[j+1].email);
                strcpy(list->subscribers[j].name, list->subscribers[j+1].name);
            }
            list->count--;
            break;
        }
    }
    pthread_mutex_unlock(&list->lock);
}

void print_mailing_list(const MailingList* list) {
    pthread_mutex_lock(&list->lock);
    for (int i = 0; i < list->count; i++) {
        printf("%s (%s)\n", list->subscribers[i].name, list->subscribers[i].email);
    }
    pthread_mutex_unlock(&list->lock);
}

int main() {
    MailingList my_list;
    init_mailing_list(&my_list);

    add_subscriber(&my_list, "John Doe", "johndoe@example.com");
    add_subscriber(&my_list, "Jane Smith", "janesmith@example.com");

    print_mailing_list(&my_list);

    remove_subscriber(&my_list, "janesmith@example.com");

    print_mailing_list(&my_list);

    add_subscriber(&my_list, "Bob Johnson", "bobjohnson@example.com");

    print_mailing_list(&my_list);

    return 0;
}