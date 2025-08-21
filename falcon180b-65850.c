//Falcon-180B DATASET v1.0 Category: Password management ; Style: Donald Knuth
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    int length = strlen(password);
    if (length > MAX_PASSWORD_LENGTH) {
        printf("Error: Password exceeds maximum length.\n");
        return;
    }

    strcpy(passwords[num_passwords].password, password);
    passwords[num_passwords].length = length;
    num_passwords++;
}

void delete_password(char* password) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].password, password) == 0) {
            break;
        }
    }

    if (i == num_passwords) {
        printf("Error: Password not found.\n");
        return;
    }

    num_passwords--;
    while (i < num_passwords) {
        strcpy(passwords[i].password, passwords[i+1].password);
        passwords[i].length = passwords[i+1].length;
        i++;
    }
}

void change_password(char* old_password, char* new_password) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].password, old_password) == 0) {
            break;
        }
    }

    if (i == num_passwords) {
        printf("Error: Password not found.\n");
        return;
    }

    strcpy(passwords[i].password, new_password);
    passwords[i].length = strlen(new_password);
}

void print_passwords() {
    printf("Passwords:\n");
    int i;
    for (i = 0; i < num_passwords; i++) {
        printf("%s (%d characters)\n", passwords[i].password, passwords[i].length);
    }
}

int main() {
    add_password("password123");
    add_password("qwertyuiop");
    print_passwords();
    delete_password("password123");
    print_passwords();
    change_password("qwertyuiop", "asdfghjkl");
    print_passwords();

    return 0;
}