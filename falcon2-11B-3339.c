//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
#include <stdio.h>
#include <string.h>

int main() {
    char password[100];
    int length, numUpper, numLower, numDigit, numSpecial;
    int minLength = 8;
    int minNumUpper = 1;
    int minNumLower = 1;
    int minNumDigit = 1;
    int minNumSpecial = 1;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    length = strlen(password);

    if(length < minLength) {
        printf("Password length must be at least %d\n", minLength);
        return 0;
    }

    numUpper = 0;
    numLower = 0;
    numDigit = 0;
    numSpecial = 0;

    for(int i = 0; i < length; i++) {
        if(password[i] >= 'A' && password[i] <= 'Z') {
            numUpper++;
        } else if(password[i] >= 'a' && password[i] <= 'z') {
            numLower++;
        } else if(password[i] >= '0' && password[i] <= '9') {
            numDigit++;
        } else if(password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*' || password[i] == '(' || password[i] == ')' || password[i] == '{' || password[i] == '}' || password[i] == '|' || password[i] == '\\' || password[i] == ';' || password[i] == ':' || password[i] == '"' || password[i] == '<' || password[i] == '>' || password[i] == '?' || password[i] == '+' || password[i] == '-' || password[i] == '=' || password[i] == '`' || password[i] == '~') {
            numSpecial++;
        }
    }

    if(numUpper < minNumUpper) {
        printf("Password must contain at least %d uppercase letters\n", minNumUpper);
    } else if(numLower < minNumLower) {
        printf("Password must contain at least %d lowercase letters\n", minNumLower);
    } else if(numDigit < minNumDigit) {
        printf("Password must contain at least %d digits\n", minNumDigit);
    } else if(numSpecial < minNumSpecial) {
        printf("Password must contain at least %d special characters\n", minNumSpecial);
    } else {
        printf("Password strength: Strong\n");
    }

    return 0;
}