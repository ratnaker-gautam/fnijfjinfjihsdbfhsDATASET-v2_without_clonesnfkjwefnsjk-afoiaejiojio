//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

typedef struct {
    char *password;
    int attempts;
} password_struct;

password_struct passwords[MAX_PASSWORDS];
int current_password = 0;

void init_passwords() {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].password = malloc(20 * sizeof(char));
        passwords[i].attempts = 0;
    }
}

void add_password(char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(password, passwords[i].password) == 0) {
            passwords[i].attempts++;
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        passwords[i].password = malloc(20 * sizeof(char));
        passwords[i].attempts = 1;
    }
}

int check_password(char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(password, passwords[i].password) == 0) {
            return passwords[i].attempts;
        }
    }
    return -1;
}

void reset_password(int index) {
    passwords[index].attempts = 0;
}

int main() {
    init_passwords();

    char *passwords[] = {"password1", "password2", "password3"};
    int i;
    for (i = 0; i < sizeof(passwords) / sizeof(char *); i++) {
        add_password(passwords[i]);
    }

    char input_password[20];
    int attempts = 0;
    while (1) {
        printf("Enter a password or 'q' to quit: ");
        fgets(input_password, 20, stdin);
        int index = check_password(input_password);
        if (index == -1) {
            printf("Incorrect password. Attempts left: %d\n", attempts);
        } else {
            reset_password(index);
            break;
        }
        attempts++;
        if (attempts >= MAX_ATTEMPTS) {
            printf("Too many incorrect attempts. Quitting...\n");
            break;
        }
    }

    return 0;
}