//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAILS];
} subscriber;

void add_subscriber(subscriber* list, int* count, const char* name, const char* email) {
    if (*count < MAX_EMAILS) {
        strcpy(list[*count].name, name);
        strcpy(list[*count].email, email);
        (*count)++;
    } else {
        printf("Error: List is full.\n");
    }
}

void remove_subscriber(subscriber* list, int* count, const char* email) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(list[i].email, email) == 0) {
            for (int j = i + 1; j < *count; j++) {
                list[j - 1] = list[j];
            }
            (*count)--;
            return;
        }
    }
    printf("Error: Email not found.\n");
}

void print_list(const subscriber* list, int count) {
    printf("Subscribers:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", list[i].name, list[i].email);
    }
}

int main() {
    subscriber list[MAX_EMAILS];
    int count = 0;

    add_subscriber(list, &count, "John Doe", "john.doe@example.com");
    add_subscriber(list, &count, "Jane Smith", "jane.smith@example.com");
    add_subscriber(list, &count, "Bill Jones", "bill.jones@example.com");

    print_list(list, count);

    remove_subscriber(list, &count, "jane.smith@example.com");

    print_list(list, count);

    return 0;
}