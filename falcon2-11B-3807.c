//Falcon2-11B DATASET v1.0 Category: Password management ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_LENGTH 50

typedef struct {
    char username[MAX_LENGTH];
    char password[MAX_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(const char* username, const char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        fprintf(stderr, "Password manager is full\n");
        return;
    }
    Password p;
    strcpy(p.username, username);
    strcpy(p.password, password);
    passwords[num_passwords++] = p;
}

void delete_password(const char* username) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            for (int j = i; j < num_passwords - 1; j++) {
                passwords[j] = passwords[j+1];
            }
            num_passwords--;
            break;
        }
    }
}

void print_all_passwords() {
    int i;
    printf("Username\tPassword\n");
    for (i = 0; i < num_passwords; i++) {
        printf("%s\t\t%s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    add_password("johnsmith", "mysecretpassword");
    add_password("janesmith", "mysecretpassword2");
    add_password("bobsmith", "mysecretpassword3");

    print_all_passwords();

    delete_password("johnsmith");

    print_all_passwords();

    return 0;
}