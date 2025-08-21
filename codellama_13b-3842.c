//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: scalable
/*
 * A scalable password strength checker program written in C
 */

#include <stdio.h>
#include <string.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 64

/*
 * Checks if a given password is strong.
 * A strong password should have at least 8 characters,
 * should not contain the user's name or email address,
 * should not be a common password, and should not contain
 * any dictionary words.
 */
int is_strong_password(char *password) {
    if (strlen(password) < PASSWORD_MIN_LENGTH) {
        return 0;
    }

    char *user_name = "John Doe";
    char *email_address = "johndoe@example.com";

    if (strstr(password, user_name) != NULL || strstr(password, email_address) != NULL) {
        return 0;
    }

    char *common_passwords[] = {"password", "qwerty", "123456", "iloveyou", "abc123"};
    for (int i = 0; i < sizeof(common_passwords) / sizeof(char *); i++) {
        if (strcmp(password, common_passwords[i]) == 0) {
            return 0;
        }
    }

    char *dictionary_words[] = {"the", "be", "to", "of", "and", "a", "in", "that", "have", "I", "it", "for", "not", "on", "with", "he", "as", "you", "do", "at", "this"};
    for (int i = 0; i < sizeof(dictionary_words) / sizeof(char *); i++) {
        if (strstr(password, dictionary_words[i]) != NULL) {
            return 0;
        }
    }

    return 1;
}

/*
 * Checks if a given password is weak.
 * A weak password should have at most 64 characters,
 * should contain the user's name or email address,
 * should be a common password, or should contain
 * any dictionary words.
 */
int is_weak_password(char *password) {
    if (strlen(password) > PASSWORD_MAX_LENGTH) {
        return 1;
    }

    char *user_name = "John Doe";
    char *email_address = "johndoe@example.com";

    if (strstr(password, user_name) != NULL || strstr(password, email_address) != NULL) {
        return 1;
    }

    char *common_passwords[] = {"password", "qwerty", "123456", "iloveyou", "abc123"};
    for (int i = 0; i < sizeof(common_passwords) / sizeof(char *); i++) {
        if (strcmp(password, common_passwords[i]) == 0) {
            return 1;
        }
    }

    char *dictionary_words[] = {"the", "be", "to", "of", "and", "a", "in", "that", "have", "I", "it", "for", "not", "on", "with", "he", "as", "you", "do", "at", "this"};
    for (int i = 0; i < sizeof(dictionary_words) / sizeof(char *); i++) {
        if (strstr(password, dictionary_words[i]) != NULL) {
            return 1;
        }
    }

    return 0;
}

int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    if (is_strong_password(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak!\n");
    }

    return 0;
}