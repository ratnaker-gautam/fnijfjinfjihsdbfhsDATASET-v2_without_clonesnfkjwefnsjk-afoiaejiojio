//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} mailing_list_entry_t;

typedef struct {
    mailing_list_entry_t list[MAX_LIST_SIZE];
    int count;
} mailing_list_t;

void init_mailing_list(mailing_list_t *list) {
    list->count = 0;
}

int add_to_mailing_list(mailing_list_t *list, const char *name, const char *email) {
    if (list->count >= MAX_LIST_SIZE) {
        return 0;
    }
    strcpy(list->list[list->count].name, name);
    strcpy(list->list[list->count].email, email);
    list->count++;
    return 1;
}

void print_mailing_list(const mailing_list_t *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%s (%s)\n", list->list[i].name, list->list[i].email);
    }
}

int main() {
    mailing_list_t mailing_list;
    init_mailing_list(&mailing_list);
    if (!add_to_mailing_list(&mailing_list, "John Doe", "john.doe@example.com")) {
        printf("Error: mailing list is full.\n");
        return 1;
    }
    if (!add_to_mailing_list(&mailing_list, "Jane Doe", "jane.doe@example.com")) {
        printf("Error: mailing list is full.\n");
        return 1;
    }
    print_mailing_list(&mailing_list);
    return 0;
}