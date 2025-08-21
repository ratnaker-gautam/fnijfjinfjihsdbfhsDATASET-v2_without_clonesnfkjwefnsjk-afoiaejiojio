//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 50
#define MIN_LENGTH 8
#define MIN_DIGITS 1
#define MIN_UPPERCASE 1
#define MIN_LOWERCASE 1
#define MIN_SPECIAL 1

int main() {
    char password[MAX_LENGTH];
    int length = 0;
    bool has_digits = false;
    bool has_uppercase = false;
    bool has_lowercase = false;
    bool has_special = false;
    int num_digits = 0;
    int num_uppercase = 0;
    int num_lowercase = 0;
    int num_special = 0;

    srand(time(NULL));

    while (length < MIN_LENGTH ||!has_digits ||!has_uppercase ||!has_lowercase ||!has_special) {
        password[length] = rand() % 94 + 33; // ASCII characters 33 to 126
        if (isdigit(password[length])) {
            has_digits = true;
            num_digits++;
        } else if (isupper(password[length])) {
            has_uppercase = true;
            num_uppercase++;
        } else if (islower(password[length])) {
            has_lowercase = true;
            num_lowercase++;
        } else {
            has_special = true;
            num_special++;
        }
        length++;
    }

    printf("Your password is: %s\n", password);
    printf("Password length: %d\n", length);
    printf("Number of digits: %d\n", num_digits);
    printf("Number of uppercase letters: %d\n", num_uppercase);
    printf("Number of lowercase letters: %d\n", num_lowercase);
    printf("Number of special characters: %d\n", num_special);

    return 0;
}