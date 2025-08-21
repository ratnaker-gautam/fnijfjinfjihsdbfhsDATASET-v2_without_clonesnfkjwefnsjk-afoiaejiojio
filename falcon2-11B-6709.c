//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: complete
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MIN_LENGTH 8
#define MIN_NUM_CHARS 3
#define MIN_UPPER_CHARS 1
#define MIN_LOWER_CHARS 1
#define MIN_SPECIAL_CHARS 1

#define WEAK 0
#define STRONG 1
#define VERY_WEAK -1

int is_strong_password(char* password) {
    int length = strlen(password);
    int num_chars = 0;
    int num_upper_chars = 0;
    int num_lower_chars = 0;
    int num_special_chars = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isalpha(c)) {
            if (isupper(c)) {
                num_upper_chars++;
            } else {
                num_lower_chars++;
            }
        } else if (isdigit(c)) {
            num_chars++;
        } else if (isalnum(c)) {
            num_chars++;
        } else {
            num_special_chars++;
        }
    }

    if (length < MIN_LENGTH) {
        return VERY_WEAK;
    }

    if (num_chars < MIN_NUM_CHARS) {
        return WEAK;
    }

    if (num_upper_chars < MIN_UPPER_CHARS) {
        return WEAK;
    }

    if (num_lower_chars < MIN_LOWER_CHARS) {
        return WEAK;
    }

    if (num_special_chars < MIN_SPECIAL_CHARS) {
        return WEAK;
    }

    return STRONG;
}

int main() {
    char password[256];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    int strength = is_strong_password(password);
    if (strength == WEAK) {
        printf("Weak\n");
    } else if (strength == STRONG) {
        printf("Strong\n");
    } else {
        printf("Very Weak\n");
    }

    return 0;
}