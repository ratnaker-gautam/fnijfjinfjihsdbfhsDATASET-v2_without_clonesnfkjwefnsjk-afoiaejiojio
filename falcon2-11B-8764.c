//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char email[100];
} User;

typedef struct {
    User* users;
    int count;
    int capacity;
} MailingList;

MailingList createList() {
    MailingList list;
    list.users = (User*)malloc(sizeof(User));
    list.count = 0;
    list.capacity = 10;
    return list;
}

void addUser(MailingList* list, const char* name, const char* email) {
    if (list->count >= list->capacity) {
        printf("Mailing list is full. Cannot add user.\n");
        return;
    }
    User newUser;
    strcpy(newUser.name, name);
    strcpy(newUser.email, email);
    list->users[list->count++] = newUser;
}

void removeUser(MailingList* list, const char* name) {
    int index = -1;
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->users[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index!= -1) {
        for (int i = index; i < list->count - 1; i++) {
            list->users[i] = list->users[i + 1];
        }
        list->count--;
    } else {
        printf("User not found.\n");
    }
}

void displayUsers(MailingList* list) {
    if (list->count == 0) {
        printf("Mailing list is empty.\n");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        printf("Name: %s, Email: %s\n", list->users[i].name, list->users[i].email);
    }
}

void sendEmail(MailingList* list, const char* subject, const char* message) {
    if (list->count == 0) {
        printf("Mailing list is empty.\n");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        printf("Sending email to %s...\n", list->users[i].email);
        // Send email code here
    }
}

int main() {
    MailingList list = createList();
    addUser(&list, "John Doe", "john@example.com");
    addUser(&list, "Jane Smith", "jane@example.com");
    displayUsers(&list);
    removeUser(&list, "Jane Smith");
    displayUsers(&list);
    sendEmail(&list, "New update", "Check out the latest updates.");
    return 0;
}