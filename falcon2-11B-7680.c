//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_NAMES 100

struct mailing_list {
    char name[MAX_NAMES];
    char email[MAX_EMAILS][MAX_EMAILS];
    int num_emails;
};

void add_email(struct mailing_list *list, char *email) {
    if (list->num_emails < MAX_EMAILS) {
        strcpy(list->email[list->num_emails], email);
        list->num_emails++;
        printf("Email added successfully.\n");
    } else {
        printf("List is full. Cannot add email.\n");
    }
}

void remove_email(struct mailing_list *list, char *email) {
    int i;
    for (i = 0; i < list->num_emails; i++) {
        if (strcmp(email, list->email[i]) == 0) {
            for (int j = i; j < list->num_emails - 1; j++) {
                strcpy(list->email[j], list->email[j + 1]);
            }
            list->num_emails--;
            printf("Email removed successfully.\n");
            return;
        }
    }
    printf("Email not found in the list.\n");
}

void display_list(struct mailing_list *list) {
    int i;
    printf("List of emails:\n");
    for (i = 0; i < list->num_emails; i++) {
        printf("%s\n", list->email[i]);
    }
}

int main() {
    struct mailing_list list;
    strcpy(list.name, "John Doe");
    list.num_emails = 0;
    printf("Enter email address (or 'q' to quit): ");
    while (1) {
        char email[MAX_EMAILS];
        scanf("%s", email);
        if (strcmp(email, "q") == 0) {
            break;
        }
        add_email(&list, email);
    }
    display_list(&list);
    return 0;
}