//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: surrealist
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int main() {
    char* password = "w!2#7y";
    int length = strlen(password);
    int upperCount = 0;
    int lowerCount = 0;
    int digitCount = 0;
    int specialCount = 0;
    int minLength = 8;
    int minUpper = 1;
    int minLower = 1;
    int minDigit = 1;
    int minSpecial = 1;

    for (int i = 0; i < length; i++) {
        char c = password[i];
        if (isupper(c)) {
            upperCount++;
        } else if (islower(c)) {
            lowerCount++;
        } else if (isdigit(c)) {
            digitCount++;
        } else if (isalnum(c) == 0) {
            specialCount++;
        }
    }

    if (length < minLength) {
        printf("Password length must be at least %d characters.\n", minLength);
        return 1;
    }

    if (upperCount < minUpper) {
        printf("Password must contain at least %d uppercase letters.\n", minUpper);
        return 1;
    }

    if (lowerCount < minLower) {
        printf("Password must contain at least %d lowercase letters.\n", minLower);
        return 1;
    }

    if (digitCount < minDigit) {
        printf("Password must contain at least %d digits.\n", minDigit);
        return 1;
    }

    if (specialCount < minSpecial) {
        printf("Password must contain at least %d special characters.\n", minSpecial);
        return 1;
    }

    printf("Password strength: %d/10\n", (upperCount + lowerCount + digitCount + specialCount) * 10 / length);

    return 0;
}