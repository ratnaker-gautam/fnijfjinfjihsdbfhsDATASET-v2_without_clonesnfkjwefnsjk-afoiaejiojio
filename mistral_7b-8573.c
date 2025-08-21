//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MIN_DIGITS 2
#define MIN_SPECIAL_CHARS 1

typedef struct {
    int length;
    int digits_count;
    int special_chars_count;
} password_stats_t;

void print_romantic_message(void) {
    printf("\nMy dear,\nYour password is as enchanting as your eyes,\n");
    printf("but let me check its strength,\n");
    printf("for the sake of our eternal love.\n");
}

int check_password_length(const char *password) {
    int length = strlen(password);
    return length >= MIN_LENGTH ? 1 : 0;
}

int check_password_digits(const char *password) {
    int digits_count = 0;
    int length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digits_count++;
        }
    }

    return digits_count >= MIN_DIGITS ? 1 : 0;
}

int check_password_special_chars(const char *password) {
    int special_chars_count = 0;
    int length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i]) && password[i] != ' ') {
            special_chars_count++;
        }
    }

    return special_chars_count >= MIN_SPECIAL_CHARS ? 1 : 0;
}

password_stats_t get_password_stats(const char *password) {
    password_stats_t stats = { 0 };

    if (!check_password_length(password)) {
        printf("Error: Password length is too short.\n");
        exit(EXIT_FAILURE);
    }

    stats.length = strlen(password);
    stats.digits_count = check_password_digits(password) ? stats.digits_count + 1 : stats.digits_count;
    stats.special_chars_count = check_password_special_chars(password) ? stats.special_chars_count + 1 : stats.special_chars_count;

    return stats;
}

int main(void) {
    char password[128];
    password_stats_t stats;

    print_romantic_message();
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (strlen(password) > 0) {
        stats = get_password_stats(password);

        printf("\nYour password is %d characters long,\n", stats.length);
        printf("has %d digits and %d special characters.\n", stats.digits_count, stats.special_chars_count);

        if (stats.digits_count >= MIN_DIGITS && stats.special_chars_count >= MIN_SPECIAL_CHARS) {
            printf("Your password is strong enough to protect our love.\n");
        } else {
            printf("Your password is weak, my dear. Please add more digits and special characters.\n");
        }
    } else {
        printf("Error: Password cannot be empty.\n");
    }

    return EXIT_SUCCESS;
}