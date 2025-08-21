//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 256
#define MAX_EMAIL_LEN 256
#define MAX_LIST_SIZE 100

typedef struct mailing_list {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} mailing_list;

mailing_list list[MAX_LIST_SIZE];
int list_size = 0;

void add_to_list(char *name, char *email) {
    if (list_size == MAX_LIST_SIZE) {
        printf("Sorry, the mailing list is full!\n");
        return;
    }

    strcpy(list[list_size].name, name);
    strcpy(list[list_size].email, email);
    list_size++;

    printf("Added %s (%s) to the mailing list.\n", name, email);
}

void remove_from_list(char *name) {
    int i;

    for (i = 0; i < list_size; i++) {
        if (strcmp(list[i].name, name) == 0) {
            break;
        }
    }

    if (i == list_size) {
        printf("Sorry, %s is not on the mailing list.\n", name);
        return;
    }

    for (; i < list_size - 1; i++) {
        list[i] = list[i + 1];
    }

    list_size--;

    printf("Removed %s from the mailing list.\n", name);
}

void print_list() {
    int i;

    printf("Mailing list:\n");
    for (i = 0; i < list_size; i++) {
        printf("%d. %s (%s)\n", i + 1, list[i].name, list[i].email);
    }
}

int main() {
    char input[256];
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "add\n") == 0) {
            printf("Enter name: ");
            fgets(name, sizeof(name), stdin);
            name[strlen(name) - 1] = '\0';

            printf("Enter email: ");
            fgets(email, sizeof(email), stdin);
            email[strlen(email) - 1] = '\0';

            add_to_list(name, email);
        } else if (strcmp(input, "remove\n") == 0) {
            printf("Enter name: ");
            fgets(name, sizeof(name), stdin);
            name[strlen(name) - 1] = '\0';

            remove_from_list(name);
        } else if (strcmp(input, "print\n") == 0) {
            print_list();
        } else if (strcmp(input, "quit\n") == 0) {
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }
    }

    return 0;
}