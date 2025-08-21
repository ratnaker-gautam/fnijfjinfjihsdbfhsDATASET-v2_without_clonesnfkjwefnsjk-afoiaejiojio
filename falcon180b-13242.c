//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} mailing_list_entry;

void add_entry(mailing_list_entry *list, int *num_entries, char *name, char *email) {
    strcpy(list[*num_entries].name, name);
    strcpy(list[*num_entries].email, email);
    (*num_entries)++;
}

void remove_entry(mailing_list_entry *list, int *num_entries, char *email) {
    int i;
    for (i = 0; i < *num_entries; i++) {
        if (strcmp(list[i].email, email) == 0) {
            memmove(&list[i], &list[i+1], sizeof(mailing_list_entry) * (*num_entries - i - 1));
            (*num_entries)--;
            return;
        }
    }
}

void print_list(mailing_list_entry *list, int num_entries) {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s: %s\n", list[i].name, list[i].email);
    }
}

int main() {
    mailing_list_entry list[100];
    int num_entries = 0;

    add_entry(list, &num_entries, "Alice", "alice@example.com");
    add_entry(list, &num_entries, "Bob", "bob@example.com");
    add_entry(list, &num_entries, "Charlie", "charlie@example.com");

    print_list(list, num_entries);

    remove_entry(list, &num_entries, "alice@example.com");

    print_list(list, num_entries);

    return 0;
}