//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 20
#define MAX_PASSWORDS 10

typedef struct {
    char *password;
    int frequency;
} password_t;

password_t passwords[MAX_PASSWORDS];
int current_password = 0;

void add_password(const char *password) {
    passwords[current_password].password = password;
    passwords[current_password].frequency = 1;
    current_password++;
}

void print_passwords() {
    for (int i = 0; i < current_password; i++) {
        printf("%d. %s\n", i + 1, passwords[i].password);
    }
}

void increment_frequency(const char *password) {
    int index = -1;
    for (int i = 0; i < current_password; i++) {
        if (strcmp(passwords[i].password, password) == 0) {
            passwords[i].frequency++;
            index = i;
            break;
        }
    }
    if (index == -1) {
        add_password(password);
    }
}

int main() {
    srand(time(NULL));

    // Generate some random passwords
    for (int i = 0; i < 10; i++) {
        char password[PASSWORD_LENGTH];
        for (int j = 0; j < PASSWORD_LENGTH; j++) {
            password[j] = 'a' + (rand() % 26);
        }
        add_password(password);
    }

    // Print the passwords
    print_passwords();

    // Increment frequency for each password
    for (int i = 0; i < 10; i++) {
        char password[PASSWORD_LENGTH];
        printf("Enter password %d: ", i + 1);
        fgets(password, PASSWORD_LENGTH, stdin);
        increment_frequency(password);
    }

    // Print the passwords again
    print_passwords();

    return 0;
}