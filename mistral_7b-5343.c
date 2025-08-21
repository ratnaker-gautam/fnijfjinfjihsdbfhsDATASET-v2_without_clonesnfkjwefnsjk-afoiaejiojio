//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DICTIONARY_SIZE 10000
#define PASSWORD_LENGTH 20

const char *dictionary[DICTIONARY_SIZE];
int words_count = 0;

void load_dictionary(const char *filename) {
    FILE *fp = fopen(filename, "r");
    char line[1024];

    if (fp == NULL) {
        printf("Error: Unable to open dictionary file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') line[len - 1] = '\0';
        dictionary[words_count++] = strdup(line);
    }

    fclose(fp);
}

int check_password_strength(const char *password) {
    int strength = 0;
    int has_digit = 0;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_dictionary_word = 0;

    for (int i = 0; i < words_count; i++) {
        if (strstr(password, dictionary[i]) != NULL) {
            has_dictionary_word = 1;
            break;
        }
    }

    for (int i = 0; i < PASSWORD_LENGTH && password[i] != '\0'; i++) {
        if (isdigit(password[i])) has_digit = 1;
        if (isupper(password[i])) has_uppercase = 1;
        if (islower(password[i])) has_lowercase = 1;
    }

    if (strlen(password) >= 12) strength += 1;
    if (has_digit) strength += 1;
    if (has_uppercase) strength += 1;
    if (has_lowercase) strength += 1;
    if (!has_dictionary_word) strength += 2;

    return strength;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <password>\n", argv[0]);
        return 1;
    }

    load_dictionary("dictionary.txt");

    const char *password = argv[1];
    int strength = check_password_strength(password);

    switch (strength) {
        case 0:
            printf("Weak password\n");
            break;
        case 1:
            printf("Medium password\n");
            break;
        case 2:
            printf("Strong password\n");
            break;
        case 3:
            printf("Very strong password\n");
            break;
        case 4:
            printf("Extremely strong password\n");
            break;
    }

    return 0;
}