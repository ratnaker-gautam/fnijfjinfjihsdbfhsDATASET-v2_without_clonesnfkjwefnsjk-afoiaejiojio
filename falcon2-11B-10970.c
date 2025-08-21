//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 16
#define MIN_UPPER 1
#define MIN_LOWER 1
#define MIN_DIGIT 1
#define MIN_SPECIAL 1

int isUpper(char c) {
    return (c >= 'A' && c <= 'Z');
}

int isLower(char c) {
    return (c >= 'a' && c <= 'z');
}

int isDigit(char c) {
    return (c >= '0' && c <= '9');
}

int isSpecial(char c) {
    return (c == '$' || c == '@' || c == '#' || c == '&' || c == '%' || c == '^' || c == '*' || c == '_');
}

int main() {
    char password[17];
    int length = 0;

    printf("Enter a password: ");
    fgets(password, 17, stdin);

    for (int i = 0; password[i]!= '\0'; i++) {
        if (isUpper(password[i]))
            length++;
        if (isLower(password[i]))
            length++;
        if (isDigit(password[i]))
            length++;
        if (isSpecial(password[i]))
            length++;
    }

    if (length < MIN_LENGTH || length > MAX_LENGTH)
        printf("Password length is not within the allowed range.\n");

    if (length < MIN_UPPER || length < MIN_LOWER || length < MIN_DIGIT || length < MIN_SPECIAL)
        printf("Password strength is weak.\n");
    else
        printf("Password strength is strong.\n");

    return 0;
}