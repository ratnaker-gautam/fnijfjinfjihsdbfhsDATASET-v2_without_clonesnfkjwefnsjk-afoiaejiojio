//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MIN_DIGITS 2
#define MIN_UPPER 2
#define MIN_LOWER 2
#define MIN_SPECIAL 1

typedef struct {
    int length;
    int digits;
    int upper;
    int lower;
    int special;
} password_stats_t;

void check_password_strength(const char *password) {
    password_stats_t stats = {0};
    int i;

    stats.length = strlen(password);

    for (i = 0; password[i] != '\0'; ++i) {
        if (isdigit(password[i])) ++stats.digits;
        else if (isupper(password[i])) ++stats.upper;
        else if (islower(password[i])) ++stats.lower;
        else if (strchr("!@#$%^&*()_+-=[]{}|\\:;\"<>,.?/~`", password[i])) ++stats.special;
    }

    printf("Thou hast entered a password of length %d:\n", stats.length);
    printf("  %s digits.\n", (stats.digits >= MIN_DIGITS) ? "Thine" : "Too few");
    printf("  %s uppercase letters.\n", (stats.upper >= MIN_UPPER) ? "Enough" : "More required");
    printf("  %s lowercase letters.\n", (stats.lower >= MIN_LOWER) ? "Enough" : "More required");
    printf("  %s special characters.\n", (stats.special >= MIN_SPECIAL) ? "Enough" : "More required\n");

    if (stats.length >= MIN_LENGTH && stats.digits >= MIN_DIGITS &&
        stats.upper >= MIN_UPPER && stats.lower >= MIN_LOWER &&
        stats.special >= MIN_SPECIAL) {
        printf("Thy password is strong and worthy of protection!\n");
    } else {
        printf("Thy password is weak and in need of improvement!\n");
    }
}

int main() {
    char password[100];

    printf("Enter thy password, noble knight:\n");
    fgets(password, sizeof(password), stdin);

    check_password_strength(password);

    return 0;
}