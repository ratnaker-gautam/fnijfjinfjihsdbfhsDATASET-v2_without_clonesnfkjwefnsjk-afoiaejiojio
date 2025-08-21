//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 20
#define MAX_PASSWORDS 5

typedef struct password_struct {
    char *password;
    int frequency;
} password_t;

password_t passwords[MAX_PASSWORDS];
int current_password = 0;

void generate_password(void);
void store_password(const char *password);
void print_passwords(void);

int main(void) {
    setpassword(NULL);
    print_passwords();
    return 0;
}

void setpassword(const char *password) {
    passwords[current_password].password = password;
    passwords[current_password].frequency = 1;
    current_password++;
    if (current_password >= MAX_PASSWORDS) {
        current_password = 0;
    }
}

void generate_password(void) {
    char password[PASSWORD_LENGTH];
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = 'a' + (rand() % 26);
    }
    store_password(password);
}

void store_password(const char *password) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].password, password) == 0) {
            passwords[i].frequency++;
            return;
        }
    }
    passwords[current_password].password = password;
    passwords[current_password].frequency = 1;
    current_password++;
    if (current_password >= MAX_PASSWORDS) {
        current_password = 0;
    }
}

void print_passwords(void) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        printf("%d. %s (%d frequency)\n", i + 1, passwords[i].password, passwords[i].frequency);
    }
}