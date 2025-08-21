//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 32
#define MIN_PASSWORD_LENGTH 8
#define UPPER_CASE_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define LOWER_CASE_CHARS "abcdefghijklmnopqrstuvwxyz"
#define NUMERIC_CHARS "0123456789"
#define SPECIAL_CHARS "!@#$%^&*()_+=-[]{}\\|;:,.<>/?`~"

int main(int argc, char *argv[]) {
    int password_length = 0;
    char *password = NULL;
    char *chars = NULL;
    int use_uppercase = 0;
    int use_lowercase = 0;
    int use_numeric = 0;
    int use_special = 0;

    if (argc < 2) {
        printf("Usage: %s [-u|-l|-n|-s] [-l <length>]\n", argv[0]);
        return 1;
    }

    while (*(++argv)) {
        if (*argv == '-u') {
            use_uppercase = 1;
        } else if (*argv == '-l') {
            use_lowercase = 1;
        } else if (*argv == '-n') {
            use_numeric = 1;
        } else if (*argv == '-s') {
            use_special = 1;
        } else if (*argv == '-l') {
            password_length = atoi(++argv);
        } else {
            printf("Invalid option: %s\n", argv);
            return 1;
        }
    }

    if (password_length < MIN_PASSWORD_LENGTH || password_length > MAX_PASSWORD_LENGTH) {
        printf("Password length must be between %d and %d\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        return 1;
    }

    chars = malloc(password_length + 1);
    if (!chars) {
        printf("Unable to allocate memory\n");
        return 1;
    }

    if (use_uppercase) {
        strcat(chars, UPPER_CASE_CHARS);
    }

    if (use_lowercase) {
        strcat(chars, LOWER_CASE_CHARS);
    }

    if (use_numeric) {
        strcat(chars, NUMERIC_CHARS);
    }

    if (use_special) {
        strcat(chars, SPECIAL_CHARS);
    }

    srand(time(NULL));
    for (int i = 0; i < password_length; i++) {
        password[i] = chars[rand() % strlen(chars)];
    }
    password[password_length] = '\0';

    printf("Generated password: %s\n", password);

    free(chars);
    free(password);

    return 0;
}