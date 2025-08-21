//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void count_chars(char *password, int *lowercase, int *uppercase, int *numbers, int *special) {
    int i = 0;
    while (password[i]) {
        if (isalpha(password[i])) {
            if (islower(password[i])) {
                (*lowercase)++;
            } else if (isupper(password[i])) {
                (*uppercase)++;
            }
        } else if (isdigit(password[i])) {
            (*numbers)++;
        } else if (!isalnum(password[i])) {
            (*special)++;
        }
        i++;
    }
}

int main() {
    char password[100];
    int length, lowercase = 0, uppercase = 0, numbers = 0, special = 0;

    printf("Enter your password: ");
    scanf("%s", password);

    length = strlen(password);

    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 1;
    }

    count_chars(password, &lowercase, &uppercase, &numbers, &special);

    if (lowercase && uppercase && numbers && special) {
        printf("Password strength: Very Strong\n");
    } else if (lowercase && uppercase && numbers) {
        printf("Password strength: Strong\n");
    } else if (lowercase && uppercase) {
        printf("Password strength: Medium\n");
    } else if (lowercase || uppercase || numbers) {
        printf("Password strength: Weak\n");
    } else {
        printf("Password strength: Very Weak\n");
    }

    return 0;
}