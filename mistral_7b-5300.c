//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define SPECIAL_CHARS "!@#$%^&*"

int has_uppercase(const char *password) {
    size_t len = strlen(password);
    for (size_t i = 0; i < len; ++i) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_digit(const char *password) {
    size_t len = strlen(password);
    for (size_t i = 0; i < len; ++i) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_special_char(const char *password) {
    size_t len = strlen(password);
    for (size_t i = 0; i < len; ++i) {
        if (strchr(SPECIAL_CHARS, password[i])) {
            return 1;
        }
    }
    return 0;
}

int contains_weak_words(const char *password) {
    const char *weak_words[] = { "password", "password123", "qwerty" };
    size_t num_weak_words = sizeof(weak_words) / sizeof(weak_words[0]);
    for (size_t i = 0; i < num_weak_words; ++i) {
        size_t len = strlen(weak_words[i]);
        if (strncmp(password, weak_words[i], len) == 0) {
            return 1;
        }
    }
    return 0;
}

int check_password_strength(const char *password) {
    if (strlen(password) < MIN_LENGTH) {
        return 0;
    }

    if (!has_uppercase(password)) {
        return 0;
    }

    if (!has_digit(password)) {
        return 0;
    }

    if (!has_special_char(password)) {
        return 0;
    }

    if (contains_weak_words(password)) {
        return 0;
    }

    return 1;
}

int main() {
    const char *password = "myStr0ngP@ssw0Rd!";
    if (check_password_strength(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }
    return 0;
}