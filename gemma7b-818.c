//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 255

typedef struct Knight {
    char name[255];
    int strength;
    int experience;
} Knight;

Knight createKnight(char *name, int strength, int experience) {
    Knight knight;
    strcpy(knight.name, name);
    knight.strength = strength;
    knight.experience = experience;
    return knight;
}

int main() {
    Knight knight = createKnight("Sir William", 10, 10);

    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int passwordStrength = calculatePasswordStrength(password);

    switch (passwordStrength) {
        case 0:
            printf("Your password is too weak. Consider using a stronger one.\n");
            break;
        case 1:
            printf("Your password is acceptable. However, you could make it stronger.\n");
            break;
        case 2:
            printf("Your password is strong. It meets the recommended criteria.\n");
            break;
        case 3:
            printf("Your password is very strong. It is difficult to crack even with modern technology.\n");
            break;
    }

    return 0;
}

int calculatePasswordStrength(char *password) {
    int passwordLength = strlen(password);
    int strength = 0;

    for (int i = 0; i < passwordLength; i++) {
        char character = password[i];

        if (isupper(character) || islower(character) || isdigit(character) || character == '_') {
            strength++;
        }
    }

    return strength;
}