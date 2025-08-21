//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: decentralized
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;
    int length = 0;

    for (int i = 0; password[i]!= '\0'; i++) {
        if (isupper(password[i])) {
            uppercase++;
        } else if (islower(password[i])) {
            lowercase++;
        } else if (isdigit(password[i])) {
            digit++;
        } else if (isalnum(password[i])) {
            if (!isupper(password[i])) {
                lowercase++;
            } else if (!isdigit(password[i])) {
                uppercase++;
            } else if (!isalnum(password[i])) {
                special++;
            }
        }
    }

    length = strlen(password);

    if (uppercase == 0 || lowercase == 0 || digit == 0 || special == 0) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one digit, and one special character.\n");
        return 1;
    }

    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 1;
    }

    printf("Password strength: ");
    if (uppercase >= 1 && lowercase >= 1 && digit >= 1 && special >= 1) {
        printf("Strong\n");
    } else if (uppercase >= 1 && lowercase >= 1 && digit >= 1) {
        printf("Medium\n");
    } else if (uppercase >= 1 && lowercase >= 1) {
        printf("Weak\n");
    } else {
        printf("Very Weak\n");
    }

    return 0;
}