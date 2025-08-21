//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100
#define EMAIL_LENGTH 50

typedef struct {
    char name[EMAIL_LENGTH];
    char email[EMAIL_LENGTH];
} Email;

Email list[MAX_LIST_SIZE];
int count = 0;

void add_email(char *name, char *email) {
    if (count >= MAX_LIST_SIZE) {
        printf("Mailing list is full!\n");
        return;
    }
    strcpy(list[count].name, name);
    strcpy(list[count].email, email);
    count++;
}

void remove_email(char *name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(list[i].name, name) == 0) {
            for (int j = i; j < count - 1; j++) {
                strcpy(list[j].name, list[j+1].name);
                strcpy(list[j].email, list[j+1].email);
            }
            count--;
            break;
        }
    }
}

void view_list() {
    int i;
    if (count == 0) {
        printf("Mailing list is empty!\n");
        return;
    }
    printf("\nMailing List:\n-------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%s: %s\n", list[i].name, list[i].email);
    }
}

int main() {
    char name[EMAIL_LENGTH], email[EMAIL_LENGTH];
    int choice, op;

    while (1) {
        printf("\n1. Add Email\n2. Remove Email\n3. View List\n4. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter email: ");
                scanf("%s", email);
                add_email(name, email);
                break;

            case 2:
                printf("Enter name to remove: ");
                scanf("%s", name);
                remove_email(name);
                break;

            case 3:
                view_list();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}