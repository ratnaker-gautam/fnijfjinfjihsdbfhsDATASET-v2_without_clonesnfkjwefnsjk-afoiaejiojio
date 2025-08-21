//Falcon-180B DATASET v1.0 Category: Password management ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char website[MAX_PASSWORD_LENGTH];
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_t;

int main() {
    password_t passwords[MAX_PASSWORDS];
    int num_passwords = 0;
    char input_buffer[MAX_PASSWORD_LENGTH];
    char *token;
    int i;

    // Initialize passwords array with empty passwords
    for (i = 0; i < MAX_PASSWORDS; i++) {
        strcpy(passwords[i].website, "");
        strcpy(passwords[i].username, "");
        strcpy(passwords[i].password, "");
    }

    while (1) {
        printf("Enter a website (or type 'list' to view saved passwords): ");
        fgets(input_buffer, MAX_PASSWORD_LENGTH, stdin);
        token = strtok(input_buffer, " ");

        // List saved passwords
        if (strcmp(token, "list") == 0) {
            printf("Saved Passwords:\n");
            for (i = 0; i < num_passwords; i++) {
                printf("%s\n", passwords[i].website);
            }
        }
        // Save password for a website
        else {
            token = strtok(NULL, " ");
            strcpy(passwords[num_passwords].website, token);

            token = strtok(NULL, " ");
            strcpy(passwords[num_passwords].username, token);

            token = strtok(NULL, " ");
            strcpy(passwords[num_passwords].password, token);

            num_passwords++;
        }
    }

    return 0;
}