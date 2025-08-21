//Falcon-180B DATASET v1.0 Category: Password management ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10
#define MAX_PASSWORD_LENGTH 50

struct Password {
    char *username;
    char *password;
};

int main() {
    int num_passwords = 0;
    struct Password passwords[MAX_PASSWORDS];

    char *input_buffer = NULL;
    size_t input_buffer_size = 0;

    while (1) {
        printf("Enter username: ");
        if (getline(&input_buffer, &input_buffer_size, stdin) == -1) {
            fprintf(stderr, "Error: getline failed\n");
            exit(EXIT_FAILURE);
        }
        if (input_buffer_size == 0) {
            continue;
        }

        printf("Enter password: ");
        if (getline(&input_buffer, &input_buffer_size, stdin) == -1) {
            fprintf(stderr, "Error: getline failed\n");
            exit(EXIT_FAILURE);
        }
        if (input_buffer_size == 0) {
            continue;
        }

        if (num_passwords == MAX_PASSWORDS) {
            printf("Error: maximum number of passwords reached\n");
            continue;
        }

        passwords[num_passwords].username = strdup(input_buffer);
        passwords[num_passwords].password = strdup(input_buffer);

        num_passwords++;
    }

    printf("Number of passwords: %d\n", num_passwords);

    for (int i = 0; i < num_passwords; i++) {
        printf("Username: %s\n", passwords[i].username);
        printf("Password: %s\n", passwords[i].password);
    }

    for (int i = 0; i < num_passwords; i++) {
        free(passwords[i].username);
        free(passwords[i].password);
    }

    free(input_buffer);
    return 0;
}