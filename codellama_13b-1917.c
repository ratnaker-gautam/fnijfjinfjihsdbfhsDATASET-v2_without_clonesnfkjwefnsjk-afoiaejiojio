//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Member;

typedef struct {
    Member members[100];
    int num_members;
} MailingList;

void add_member(MailingList *list, char *name, char *email) {
    if (list->num_members >= 100) {
        printf("List is full\n");
        return;
    }
    strcpy(list->members[list->num_members].name, name);
    strcpy(list->members[list->num_members].email, email);
    list->num_members++;
}

void remove_member(MailingList *list, char *name) {
    int i;
    for (i = 0; i < list->num_members; i++) {
        if (strcmp(list->members[i].name, name) == 0) {
            list->num_members--;
            memmove(&list->members[i], &list->members[i+1], sizeof(Member) * (list->num_members - i));
            break;
        }
    }
}

void print_list(MailingList *list) {
    int i;
    for (i = 0; i < list->num_members; i++) {
        printf("%s <%s>\n", list->members[i].name, list->members[i].email);
    }
}

int main() {
    MailingList list;
    list.num_members = 0;

    add_member(&list, "John Doe", "john.doe@example.com");
    add_member(&list, "Jane Doe", "jane.doe@example.com");
    add_member(&list, "John Smith", "john.smith@example.com");

    remove_member(&list, "Jane Doe");

    print_list(&list);

    return 0;
}