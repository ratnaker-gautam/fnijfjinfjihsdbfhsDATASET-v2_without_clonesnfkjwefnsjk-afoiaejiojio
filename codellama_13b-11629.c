//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MAILING_LIST_SIZE 100
#define MAX_EMAIL_LENGTH 50

typedef struct {
    char email[MAX_EMAIL_LENGTH + 1];
    char name[MAX_EMAIL_LENGTH + 1];
} mailing_list_item_t;

void add_to_mailing_list(mailing_list_item_t *mailing_list, int *size, char *email, char *name) {
    if (*size < MAX_MAILING_LIST_SIZE) {
        strcpy(mailing_list[*size].email, email);
        strcpy(mailing_list[*size].name, name);
        (*size)++;
    } else {
        printf("Mailing list is full, cannot add %s\n", email);
    }
}

void remove_from_mailing_list(mailing_list_item_t *mailing_list, int *size, char *email) {
    int i;
    for (i = 0; i < *size; i++) {
        if (strcmp(mailing_list[i].email, email) == 0) {
            memmove(&mailing_list[i], &mailing_list[i + 1], (*size - i - 1) * sizeof(mailing_list_item_t));
            (*size)--;
            break;
        }
    }
}

void print_mailing_list(mailing_list_item_t *mailing_list, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s (%s)\n", mailing_list[i].email, mailing_list[i].name);
    }
}

int main() {
    mailing_list_item_t mailing_list[MAX_MAILING_LIST_SIZE];
    int size = 0;

    add_to_mailing_list(mailing_list, &size, "john.doe@example.com", "John Doe");
    add_to_mailing_list(mailing_list, &size, "jane.doe@example.com", "Jane Doe");
    add_to_mailing_list(mailing_list, &size, "john.smith@example.com", "John Smith");

    remove_from_mailing_list(mailing_list, &size, "john.doe@example.com");

    print_mailing_list(mailing_list, size);

    return 0;
}