//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define MAX_EMAIL_LEN 100

typedef struct Member {
    char email[MAX_EMAIL_LEN];
} Member;

typedef struct MailingList {
    Member members[MAX_MEMBERS];
    int size;
    char name[50];
} MailingList;

void initList(MailingList *list, const char *name) {
    strcpy(list->name, name);
    list->size = 0;
}

int addMember(MailingList *list, const char *email) {
    if (list->size >= MAX_MEMBERS) {
        printf("Mailing list is full. Cannot add more members.\n");
        return -1;
    }
    strcpy(list->members[list->size++].email, email);
    printf("Added %s to %s mailing list.\n", email, list->name);
    return 0;
}

int removeMember(MailingList *list, const char *email) {
    for (int i = 0; i < list->size; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            // Shift members
            for (int j = i; j < list->size - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->size--;
            printf("Removed %s from %s mailing list.\n", email, list->name);
            return 0;
        }
    }
    printf("Member %s not found in the mailing list.\n", email);
    return -1;
}

void sendEmail(const MailingList *list, const char *subject, const char *body) {
    printf("Sending email to %s mailing list\n", list->name);
    printf("Subject: %s\n", subject);
    printf("Body: %s\n\n", body);
    for (int i = 0; i < list->size; i++) {
        printf("Email sent to: %s\n", list->members[i].email);
    }
}

void displayMembers(const MailingList *list) {
    printf("Members of %s mailing list:\n", list->name);
    for (int i = 0; i < list->size; i++) {
        printf(" - %s\n", list->members[i].email);
    }
}

void shapeShift() {
    printf("---- Shape Shifting Manager ----\n");
    printf("This function motivates shape-shifting functionality!\n");
    printf("Transforming the program based on the operations performed.\n\n");
}

int main() {
    MailingList mailingList;
    initList(&mailingList, "Weekly Newsletter");

    addMember(&mailingList, "alice@example.com");
    addMember(&mailingList, "bob@example.com");
    displayMembers(&mailingList);
    
    sendEmail(&mailingList, "Hello everyone!", "Welcome to our mailing list!");

    removeMember(&mailingList, "bob@example.com");
    displayMembers(&mailingList);

    shapeShift(); // Call the shape-shifting feature
    
    addMember(&mailingList, "charlie@example.com");
    displayMembers(&mailingList);
    
    sendEmail(&mailingList, "Upcoming Event", "Join us for an exciting event next week!");

    removeMember(&mailingList, "eve@example.com"); // Trying to remove non-existent member

    shapeShift(); // Invoking the shape-shifting feature again
    
    return 0;
}