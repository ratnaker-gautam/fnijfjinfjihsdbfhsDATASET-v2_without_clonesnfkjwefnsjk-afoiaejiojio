//Falcon-180B DATASET v1.0 Category: Password management ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_PASSWORDS 100

struct password {
    char *username;
    char *password;
};

int main() {
    int num_passwords = 0;
    struct password *passwords = (struct password *) malloc(MAX_PASSWORDS * sizeof(struct password));

    char input[100];
    while (fgets(input, 100, stdin)!= NULL) {
        if (strlen(input) > 0) {
            char *username = strtok(input, ":");
            char *password = strtok(NULL, ":");

            if (username!= NULL && password!= NULL) {
                passwords[num_passwords].username = strdup(username);
                passwords[num_passwords].password = strdup(password);

                num_passwords++;
            } else {
                printf("Invalid input: %s\n", input);
            }
        }
    }

    printf("Enter the number of passwords to generate:\n");
    int num_passwords_to_generate;
    scanf("%d", &num_passwords_to_generate);

    srand(time(NULL));
    for (int i = 0; i < num_passwords_to_generate; i++) {
        int length = rand() % 10 + 8;
        char *password = (char *) malloc(length * sizeof(char));

        for (int j = 0; j < length; j++) {
            char c = rand() % 26 + 'a';
            password[j] = c;
        }

        printf("Password %d:\n", i + 1);
        printf("Username: %s\n", passwords[i].username);
        printf("Password: %s\n\n", password);

        free(password);
    }

    for (int i = 0; i < num_passwords; i++) {
        free(passwords[i].username);
        free(passwords[i].password);
    }

    free(passwords);

    return 0;
}