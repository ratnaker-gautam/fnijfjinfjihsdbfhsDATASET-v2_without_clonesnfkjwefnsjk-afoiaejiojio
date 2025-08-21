//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 1000
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subs[MAX_LIST_SIZE];
    int count;
} MailingList;

void add_subscriber(MailingList* list, char* name, char* email) {
    if (list->count < MAX_LIST_SIZE) {
        strcpy(list->subs[list->count].name, name);
        strcpy(list->subs[list->count].email, email);
        list->count++;
    } else {
        printf("Mailing list is full.\n");
    }
}

void remove_subscriber(MailingList* list, int index) {
    if (index >= 0 && index < list->count) {
        memmove(&list->subs[index], &list->subs[index + 1], sizeof(Subscriber) * (list->count - index - 1));
        list->count--;
    } else {
        printf("Invalid index.\n");
    }
}

void print_mailing_list(MailingList list) {
    for (int i = 0; i < list.count; i++) {
        printf("%s (%s)\n", list.subs[i].name, list.subs[i].email);
    }
}

int main() {
    MailingList my_list = {0};
    char name[MAX_NAME_LENGTH], email[MAX_EMAIL_LENGTH];
    int choice, index;

    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add subscriber\n");
        printf("2. Remove subscriber\n");
        printf("3. Print mailing list\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter email: ");
                scanf("%s", email);
                add_subscriber(&my_list, name, email);
                break;
            case 2:
                printf("Enter index: ");
                scanf("%d", &index);
                remove_subscriber(&my_list, index);
                break;
            case 3:
                print_mailing_list(my_list);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}