//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: detailed
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main() {
    char password[100];
    int min_length = 8;
    int num_lowercase = 0;
    int num_uppercase = 0;
    int num_numbers = 0;
    int num_special_chars = 0;

    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    for (int i = 0; password[i]; i++) {
        if (isalpha(password[i])) {
            if (isupper(password[i])) {
                num_uppercase++;
            } else {
                num_lowercase++;
            }
        } else if (isdigit(password[i])) {
            num_numbers++;
        } else {
            if (isalnum(password[i])) {
                if (isupper(password[i])) {
                    num_uppercase++;
                } else {
                    num_lowercase++;
                }
                if (isdigit(password[i])) {
                    num_numbers++;
                }
            }
            num_special_chars++;
        }
    }

    if (strlen(password) >= min_length && num_lowercase >= 1 && num_uppercase >= 1 && num_numbers >= 1 && num_special_chars >= 1) {
        printf("Password strength: Strong\n");
    } else if (strlen(password) >= min_length && num_lowercase >= 1 && num_uppercase >= 1 && num_numbers >= 1 && num_special_chars >= 0) {
        printf("Password strength: Medium\n");
    } else if (strlen(password) >= min_length && num_lowercase >= 1 && num_uppercase >= 1 && num_numbers >= 0) {
        printf("Password strength: Weak\n");
    } else {
        printf("Password strength: Very Weak\n");
    }

    return 0;
}