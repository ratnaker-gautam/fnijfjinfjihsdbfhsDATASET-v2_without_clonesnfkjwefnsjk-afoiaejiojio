//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MAILING_LIST_SIZE 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_EMAIL_LENGTH];
} mailing_list_entry;

typedef struct {
    mailing_list_entry entries[MAX_MAILING_LIST_SIZE];
    int size;
} mailing_list;

void init_mailing_list(mailing_list *list) {
    list->size = 0;
}

void add_entry(mailing_list *list, char *email, char *name) {
    if (list->size >= MAX_MAILING_LIST_SIZE) {
        printf("Error: mailing list is full\n");
        return;
    }

    strcpy(list->entries[list->size].email, email);
    strcpy(list->entries[list->size].name, name);
    list->size++;
}

void remove_entry(mailing_list *list, char *email) {
    int i;
    for (i = 0; i < list->size; i++) {
        if (strcmp(list->entries[i].email, email) == 0) {
            list->size--;
            memmove(&list->entries[i], &list->entries[i + 1], (list->size - i) * sizeof(mailing_list_entry));
            return;
        }
    }
    printf("Error: email not found in mailing list\n");
}

void print_mailing_list(mailing_list *list) {
    int i;
    for (i = 0; i < list->size; i++) {
        printf("%s <%s>\n", list->entries[i].name, list->entries[i].email);
    }
}

int main() {
    mailing_list list;
    init_mailing_list(&list);

    add_entry(&list, "john.doe@example.com", "John Doe");
    add_entry(&list, "jane.doe@example.com", "Jane Doe");
    add_entry(&list, "john.smith@example.com", "John Smith");

    print_mailing_list(&list);

    remove_entry(&list, "john.doe@example.com");
    print_mailing_list(&list);

    return 0;
}