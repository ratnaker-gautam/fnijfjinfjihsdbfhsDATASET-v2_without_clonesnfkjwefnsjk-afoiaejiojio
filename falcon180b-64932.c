//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32
#define LOWER_CASE "abcdefghijklmnopqrstuvwxyz"
#define UPPER_CASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define NUMBERS "0123456789"
#define SPECIAL_CHARS "!@#$%^&*()_-+=[]{}\\|;:'\",.<>/?"

int main() {
    char password[MAX_LENGTH + 1];
    int length = 0;
    int contains_lower = 0;
    int contains_upper = 0;
    int contains_numbers = 0;
    int contains_special = 0;

    srand(time(NULL));

    do {
        printf("Enter a password: ");
        fgets(password, MAX_LENGTH + 1, stdin);
        length = strlen(password);

        if (length < MIN_LENGTH || length > MAX_LENGTH) {
            printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        } else {
            contains_lower = 0;
            contains_upper = 0;
            contains_numbers = 0;
            contains_special = 0;

            for (int i = 0; i < length; i++) {
                if (isalpha(password[i])) {
                    if (isupper(password[i])) {
                        contains_upper = 1;
                    } else if (islower(password[i])) {
                        contains_lower = 1;
                    }
                } else if (isdigit(password[i])) {
                    contains_numbers = 1;
                } else {
                    for (int j = 0; j < strlen(SPECIAL_CHARS); j++) {
                        if (password[i] == SPECIAL_CHARS[j]) {
                            contains_special = 1;
                            break;
                        }
                    }
                }
            }

            if (!contains_lower) {
                printf("Password must contain at least one lowercase letter.\n");
            } else if (!contains_upper) {
                printf("Password must contain at least one uppercase letter.\n");
            } else if (!contains_numbers) {
                printf("Password must contain at least one number.\n");
            } else if (!contains_special) {
                printf("Password must contain at least one special character.\n");
            } else {
                printf("Password is strong.\n");
            }
        }
    } while (1);

    return 0;
}