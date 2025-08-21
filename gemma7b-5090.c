//Gemma-7B DATASET v1.0 Category: Password management ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10
#define MAX_PASSWORD_LEN 255

char passwords[MAX_PASSWORDS][MAX_PASSWORD_LEN];

void generate_password() {
    int i, j, r, flag = 0;
    char password[MAX_PASSWORD_LEN];

    printf("Enter a new password: ");
    scanf("%s", password);

    for (i = 0; i < MAX_PASSWORDS; i++) {
        for (j = 0; passwords[i][j] != '\0'; j++) {
            if (strcmp(password, passwords[i]) == 0) {
                flag = 1;
            }
        }
    }

    if (flag == 0) {
        strcpy(passwords[r], password);
        r++;
    } else {
        printf("Error: Password already exists.\n");
    }
}

int main() {
    int i, r = 0;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i][0] = '\0';
    }

    while (1) {
        generate_password();
        printf("Press 'q' to quit: ");
        char quit;
        scanf(" %c", &quit);

        if (quit == 'q') {
            break;
        }
    }

    return 0;
}