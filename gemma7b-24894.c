//Gemma-7B DATASET v1.0 Category: Password management ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char *name;
    char *password;
    int valid;
} Password;

int main() {
    Password passwords[MAX_PASSWORDS];

    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = NULL;
        passwords[i].password = NULL;
        passwords[i].valid = 0;
    }

    int num_passwords = 0;

    while (1) {
        char input[256];
        char *name = NULL;
        char *password = NULL;

        printf("Enter a password name: ");
        scanf("%s", input);

        name = strdup(input);

        printf("Enter a password: ");
        scanf("%s", input);

        password = strdup(input);

        int valid = 1;

        for (int i = 0; i < num_passwords; i++) {
            if (passwords[i].name && strcmp(passwords[i].name, name) == 0) {
                valid = 0;
            }
        }

        if (valid) {
            passwords[num_passwords].name = name;
            passwords[num_passwords].password = password;
            passwords[num_passwords].valid = 1;
            num_passwords++;
            printf("Password added.\n");
        } else {
            printf("Error: password already exists.\n");
        }

        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}