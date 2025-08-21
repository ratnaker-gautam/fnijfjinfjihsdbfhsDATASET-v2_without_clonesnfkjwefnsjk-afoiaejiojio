//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <string.h>

typedef struct {
    int length;
    int uppercase;
    int lowercase;
    int digits;
    int special_characters;
} PasswordStrength;

int calculate_strength(char* password) {
    PasswordStrength strength;
    int i;
    strength.length = 0;
    strength.uppercase = 0;
    strength.lowercase = 0;
    strength.digits = 0;
    strength.special_characters = 0;

    for (i = 0; password[i]!= '\0'; i++) {
        if (isupper(password[i])) {
            strength.uppercase++;
        } else if (islower(password[i])) {
            strength.lowercase++;
        } else if (isdigit(password[i])) {
            strength.digits++;
        } else if (isalpha(password[i])) {
            strength.special_characters++;
        }

        strength.length++;
    }

    return strength.length + strength.uppercase + strength.lowercase + strength.digits + strength.special_characters;
}

int main() {
    char password[100];
    int strength;

    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);

    strength = calculate_strength(password);

    if (strength < 10) {
        printf("Password strength: weak\n");
    } else if (strength >= 10 && strength < 20) {
        printf("Password strength: medium\n");
    } else {
        printf("Password strength: strong\n");
    }

    return 0;
}