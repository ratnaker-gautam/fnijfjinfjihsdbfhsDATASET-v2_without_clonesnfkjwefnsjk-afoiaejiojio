//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MIN_LENGTH 8
#define MIN_DIGITS 2
#define MIN_UPPER 2
#define MIN_LOWER 2
#define MIN_SPECIAL 1

#define MAX_TRIES 3
#define DELAY_MS 100

const char *special_chars = "!@#$%^&*()_+-=[]{}|;:,.<>/?`~";

int check_password_strength(const char *password) {
    size_t len = strlen(password);
    int digits = 0, upper = 0, lower = 0, special = 0;

    for (size_t i = 0; i < len; ++i) {
        if (isdigit(password[i])) ++digits;
        if (isupper(password[i])) ++upper;
        if (islower(password[i])) ++lower;
        if (strchr(special_chars, password[i])) ++special;
    }

    return digits >= MIN_DIGITS &&
           upper >= MIN_UPPER &&
           lower >= MIN_LOWER &&
           special >= MIN_SPECIAL &&
           len >= MIN_LENGTH;
}

int main(void) {
    srand(time(NULL));
    char password[33] = {0};
    int tries = 0;

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password (min. %d chars): ", MIN_LENGTH);
    fgets(password, sizeof(password), stdin);

    while (check_password_strength(password) == 0 && tries < MAX_TRIES) {
        tries++;
        printf("\nPassword does not meet the minimum requirements.\n");
        printf("Let me generate a random one for you:\n");

        for (size_t i = 0; i < MIN_LENGTH; ++i) {
            int r = rand() % 6;
            if (r < 2) password[i] = (rand() % 10) + '0';
            else if (r < 4) password[i] = (rand() % 26) + 'a';
            else if (r < 5) password[i] = (rand() % 26) + 'A';
            else password[i] = special_chars[rand() % strlen(special_chars)];
        }

        printf("Your new password is: %s\n", password);
        printf("Please enter it to continue: ");
        fgets(password, sizeof(password), stdin);
    }

    if (tries >= MAX_TRIES) {
        printf("\nSorry, you have reached the maximum number of tries.\n");
        return 1;
    }

    printf("\nYour password meets the minimum requirements.\n");
    printf("Keep it safe!\n");

    while (1) {
        printf("\nPress ENTER to exit...\n");
        getchar();
        getchar();
        break;
    }

    return 0;
}