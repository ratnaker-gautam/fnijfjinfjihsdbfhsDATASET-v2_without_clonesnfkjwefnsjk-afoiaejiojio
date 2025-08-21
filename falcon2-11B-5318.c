//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

struct user {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
};

struct mailingList {
    int numUsers;
    struct user* users;
};

struct mailingList createMailingList() {
    struct mailingList ml;
    ml.numUsers = 0;
    ml.users = NULL;
    return ml;
}

int addUser(struct mailingList ml, char* name, char* email) {
    if (ml.numUsers == 0) {
        ml.users = malloc(1 * sizeof(struct user));
        if (ml.users == NULL) {
            printf("Error: Failed to allocate memory.\n");
            return 1;
        }
    }
    else {
        ml.users = realloc(ml.users, (ml.numUsers + 1) * sizeof(struct user));
        if (ml.users == NULL) {
            printf("Error: Failed to allocate memory.\n");
            return 1;
        }
    }

    strcpy(ml.users[ml.numUsers].name, name);
    strcpy(ml.users[ml.numUsers].email, email);

    ml.numUsers++;

    return 0;
}

void printMailingList(struct mailingList ml) {
    printf("Mailing List:\n");
    for (int i = 0; i < ml.numUsers; i++) {
        printf("User %d: %s (%s)\n", i + 1, ml.users[i].name, ml.users[i].email);
    }
}

int main() {
    struct mailingList ml = createMailingList();

    addUser(ml, "Alice", "alice@example.com");
    addUser(ml, "Bob", "bob@example.com");
    addUser(ml, "Charlie", "charlie@example.com");

    printMailingList(ml);

    return 0;
}