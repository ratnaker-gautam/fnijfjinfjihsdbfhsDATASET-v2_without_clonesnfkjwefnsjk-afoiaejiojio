//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 10

struct user {
    char name[100];
    char email[100];
};

struct user users[MAX_USERS];
int num_users = 0;

void add_user(const char* name, const char* email) {
    if (num_users < MAX_USERS) {
        strcpy(users[num_users].name, name);
        strcpy(users[num_users].email, email);
        num_users++;
    } else {
        printf("Mailing list is full!\n");
    }
}

void remove_user(const char* name) {
    for (int i = 0; i < num_users; i++) {
        if (strcmp(users[i].name, name) == 0) {
            for (int j = i; j < num_users - 1; j++) {
                users[j] = users[j + 1];
            }
            num_users--;
            break;
        }
    }
}

char* search_user(const char* name) {
    for (int i = 0; i < num_users; i++) {
        if (strcmp(users[i].name, name) == 0) {
            return users[i].email;
        }
    }
    return NULL;
}

int main() {
    add_user("John Doe", "john.doe@example.com");
    add_user("Jane Smith", "jane.smith@example.com");
    remove_user("John Doe");
    printf("Email of Jane Smith: %s\n", search_user("Jane Smith"));
    return 0;
}