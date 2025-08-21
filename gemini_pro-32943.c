//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 256
#define MAX_EMAIL_LENGTH 256
#define MAX_LIST_SIZE 100

typedef struct mailing_list_entry {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} mailing_list_entry;

typedef struct mailing_list {
    mailing_list_entry entries[MAX_LIST_SIZE];
    int size;
} mailing_list;

void init_mailing_list(mailing_list *list) {
    list->size = 0;
}

int add_to_mailing_list(mailing_list *list, const char *name, const char *email) {
    if (list->size >= MAX_LIST_SIZE) {
        return -1;
    }

    strcpy(list->entries[list->size].name, name);
    strcpy(list->entries[list->size].email, email);
    list->size++;

    return 0;
}

int remove_from_mailing_list(mailing_list *list, const char *email) {
    int i;

    for (i = 0; i < list->size; i++) {
        if (strcmp(list->entries[i].email, email) == 0) {
            break;
        }
    }

    if (i == list->size) {
        return -1;
    }

    for (; i < list->size - 1; i++) {
        list->entries[i] = list->entries[i + 1];
    }

    list->size--;

    return 0;
}

void print_mailing_list(const mailing_list *list) {
    int i;

    for (i = 0; i < list->size; i++) {
        printf("%s (%s)\n", list->entries[i].name, list->entries[i].email);
    }
}

int main(void) {
    mailing_list list;
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    int choice;

    init_mailing_list(&list);

    do {
        printf("1. Add to mailing list\n");
        printf("2. Remove from mailing list\n");
        printf("3. Print mailing list\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf(" %[^\n]s", name);
                printf("Enter email: ");
                scanf(" %[^\n]s", email);
                if (add_to_mailing_list(&list, name, email) == 0) {
                    printf("Added to mailing list.\n");
                } else {
                    printf("Error adding to mailing list.\n");
                }
                break;
            case 2:
                printf("Enter email: ");
                scanf(" %[^\n]s", email);
                if (remove_from_mailing_list(&list, email) == 0) {
                    printf("Removed from mailing list.\n");
                } else {
                    printf("Error removing from mailing list.\n");
                }
                break;
            case 3:
                print_mailing_list(&list);
                break;
            case 4:
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}