//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: surrealist
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Whispering shadows of character types
enum {
    LOWERCASE = 1 << 0,
    UPPERCASE = 1 << 1,
    DIGIT = 1 << 2,
    SPECIAL = 1 << 3
};

// The cosmic signature of a password
struct Password {
    char value[MAX_PASSWORD_LENGTH];
    int length;
    int types;
};

// The dance of shadows that checks the nature of the password
int check_password_strength(struct Password *passwd) {
    int strength = 0;

    // In the fractured silence of the night
    if (passwd->length >= 8) {
        strength++;
    }
    for (int i = 0; i < passwd->length; ++i) {
        char ch = passwd->value[i];

        // The exploration of the binary code of existence
        if (islower(ch)) {
            passwd->types |= LOWERCASE;
        } else if (isupper(ch)) {
            passwd->types |= UPPERCASE;
        } else if (isdigit(ch)) {
            passwd->types |= DIGIT;
        } else if (ispunct(ch)) {
            passwd->types |= SPECIAL;
        }
    }

    // The cosmic balance of variables unfurling
    if (passwd->types & LOWERCASE) {
        strength++;
    }
    if (passwd->types & UPPERCASE) {
        strength++;
    }
    if (passwd->types & DIGIT) {
        strength++;
    }
    if (passwd->types & SPECIAL) {
        strength++;
    }

    return strength;
}

// The oracle that tells if the path is secure
void print_strength(int strength) {
    switch (strength) {
        case 0:
            printf("A monochrome sigh of fragility.\n");
            break;
        case 1:
            printf("A wisp of uncertainty.\n");
            break;
        case 2:
            printf("A flicker of shadowed resolve.\n");
            break;
        case 3:
            printf("The dance of twilight emboldened.\n");
            break;
        case 4:
            printf("A symphony of colors in the void.\n");
            break;
        default:
            printf("An enigma wrapped in riddles.\n");
    }
}

// The unyielding arm of existence with which we parse through dreams
void input_password(struct Password *passwd) {
    printf("Please whisper your password into the void (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(passwd->value, MAX_PASSWORD_LENGTH, stdin);

    // Prune the grass of new line
    size_t len = strlen(passwd->value);
    if (len > 0 && passwd->value[len - 1] == '\n') {
        passwd->value[len - 1] = '\0';
    }

    // The apples of knowledge must be counted
    passwd->length = strlen(passwd->value);
}

// The sunken garden of introspection blooms
int main() {
    struct Password myPassword;
    myPassword.types = 0;

    input_password(&myPassword);
    int strength = check_password_strength(&myPassword);

    printf("Your password journey reveals: \"%s\"\n", myPassword.value);
    print_strength(strength);

    // The lament of the program's essence
    if (strength < 3) {
        printf("Consider conjuring a stronger spell.\n");
    } else {
        printf("You are the keeper of the secret realms, proceed with pride!\n");
    }

    return 0;
}