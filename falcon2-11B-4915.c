//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: puzzling
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main() {
    srand(time(NULL)); // for randomization

    char password[100]; // declare password variable
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin); // get input from user

    int len = strlen(password); // get length of password

    // check if password length is between 8 and 20 characters
    if (len < 8 || len > 20) {
        printf("Password length must be between 8 and 20 characters.\n");
        return 1; // exit program if password is too short or too long
    }

    // check if password contains at least one uppercase letter, one lowercase letter, one digit, and one special character
    if (isupper(password[0]) && islower(password[1]) && isdigit(password[2]) && isspace(password[3]) && isspace(password[4]) && isspace(password[5]) && isspace(password[6]) && isspace(password[7]) && isspace(password[8]) && isspace(password[9]) && isspace(password[10]) && isspace(password[11]) && isspace(password[12]) && isspace(password[13]) && isspace(password[14]) && isspace(password[15]) && isspace(password[16]) && isspace(password[17]) && isspace(password[18]) && isspace(password[19])) {
        printf("Password is too weak. Please try again.\n");
        return 1; // exit program if password is too weak
    }

    // check if password contains at least one special character (not an alphanumeric character)
    int special = 0;
    for (int i = 0; i < len; i++) {
        if (!isalnum(password[i])) {
            special = 1;
            break;
        }
    }
    if (special == 0) {
        printf("Password is too weak. Please try again.\n");
        return 1; // exit program if password is too weak
    }

    // check if password contains at least one digit
    int digit = 0;
    for (int i = 0; i < len; i++) {
        if (isdigit(password[i])) {
            digit = 1;
            break;
        }
    }
    if (digit == 0) {
        printf("Password is too weak. Please try again.\n");
        return 1; // exit program if password is too weak
    }

    // check if password contains at least one uppercase letter
    int uppercase = 0;
    for (int i = 0; i < len; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
            break;
        }
    }
    if (uppercase == 0) {
        printf("Password is too weak. Please try again.\n");
        return 1; // exit program if password is too weak
    }

    // check if password contains at least one lowercase letter
    int lowercase = 0;
    for (int i = 0; i < len; i++) {
        if (islower(password[i])) {
            lowercase = 1;
            break;
        }
    }
    if (lowercase == 0) {
        printf("Password is too weak. Please try again.\n");
        return 1; // exit program if password is too weak
    }

    // check if password contains at least one of each special character, digit, uppercase letter, and lowercase letter
    if ((special == 0) || (digit == 0) || (uppercase == 0) || (lowercase == 0)) {
        printf("Password is too weak. Please try again.\n");
        return 1; // exit program if password is too weak
    }

    // if all checks pass, password is strong
    printf("Password is strong.\n");

    return 0;
}