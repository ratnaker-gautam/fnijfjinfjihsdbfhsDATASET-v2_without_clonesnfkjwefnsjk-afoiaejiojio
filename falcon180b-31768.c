//Falcon-180B DATASET v1.0 Category: Password management ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 16
#define SALT_LENGTH 32

typedef struct {
    char username[32];
    char password[PASSWORD_LENGTH];
} Password;

void generate_password(Password *p) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int i;

    for (i = 0; i < PASSWORD_LENGTH; i++) {
        p->password[i] = charset[rand() % strlen(charset)];
    }
}

void generate_salt(char *salt) {
    int i;

    for (i = 0; i < SALT_LENGTH; i++) {
        salt[i] = rand() % 256;
    }
}

void hash_password(Password *p, char *salt) {
    int i;

    for (i = 0; i < PASSWORD_LENGTH; i++) {
        p->password[i] ^= salt[i % SALT_LENGTH];
    }
}

int main() {
    Password passwords[MAX_PASSWORDS];
    char salt[SALT_LENGTH];
    int num_passwords = 0;
    int i;

    srand(time(NULL));

    while (num_passwords < MAX_PASSWORDS) {
        generate_password(&passwords[num_passwords]);
        generate_salt(salt);
        hash_password(&passwords[num_passwords], salt);
        num_passwords++;
    }

    printf("Username\tPassword\n");
    for (i = 0; i < num_passwords; i++) {
        printf("%s\t%s\n", passwords[i].username, passwords[i].password);
    }

    return 0;
}