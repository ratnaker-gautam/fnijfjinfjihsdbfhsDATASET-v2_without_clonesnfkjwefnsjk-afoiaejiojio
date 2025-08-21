//Falcon-180B DATASET v1.0 Category: Password management ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 16
#define SALT_LENGTH 8

struct Password {
    char password[PASSWORD_LENGTH];
    char salt[SALT_LENGTH];
    time_t creation_time;
};

void generate_salt(char *salt) {
    for (int i = 0; i < SALT_LENGTH; i++) {
        salt[i] = 'a' + rand() % 26;
    }
    salt[SALT_LENGTH - 1] = '\0';
}

void generate_password(char *password, const char *salt) {
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = 'a' + rand() % 26;
    }
    password[PASSWORD_LENGTH - 1] = '\0';
}

int compare_passwords(const char *password1, const char *password2) {
    return strcmp(password1, password2) == 0;
}

int main() {
    srand(time(NULL));
    char *passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    while (num_passwords < MAX_PASSWORDS) {
        struct Password password;
        generate_salt(password.salt);
        generate_password(password.password, password.salt);
        password.creation_time = time(NULL);

        int found = 0;
        for (int i = 0; i < num_passwords; i++) {
            if (compare_passwords(passwords[i], password.password)) {
                found = 1;
                break;
            }
        }

        if (!found) {
            passwords[num_passwords++] = strdup(password.password);
        }
    }

    for (int i = 0; i < num_passwords; i++) {
        printf("Password %d: %s\n", i + 1, passwords[i]);
        printf("Creation time: %s\n\n", ctime(&passwords[i][PASSWORD_LENGTH]));
    }

    return 0;
}