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
} password_strength;

void count_password_stats(const char *password, password_strength *stats) {
    stats->length = strlen(password);
    stats->digits = 0;
    stats->upper = 0;
    stats->lower = 0;
    stats->special = 0;

    for (size_t i = 0; password[i]; i++) {
        if (isdigit(password[i])) stats->digits++;
        else if (isupper(password[i])) stats->upper++;
        else if (islower(password[i])) stats->lower++;
        else stats->special++;
    }
}

int main(void) {
    char password[MIN_LENGTH + 1];
    password_strength stats;

    printf("Enter thy password, brave knight:\n");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    count_password_stats(password, &stats);

    printf("\nThou password, 'tis of length %d,\n", stats.length);
    printf("  hast %d digit(s), %d uppercase letter(s),\n", stats.digits, stats.upper);
    printf("  %d lowercase letter(s), and %d special character(s).\n", stats.lower, stats.special);

    if (stats.length >= MIN_LENGTH &&
        stats.digits >= MIN_DIGITS &&
        stats.upper >= MIN_UPPER &&
        stats.lower >= MIN_LOWER &&
        stats.special >= MIN_SPECIAL) {
        printf("Thy password, brave knight, is strong!\n");
    } else {
        printf("Thy password, brave knight, is weak!\n");
        printf("Consider adding more complexity.\n");
    }

    return 0;
}