//Falcon2-11B DATASET v1.0 Category: Password management ; Style: minimalist
#include <stdio.h>

/* Function to check the strength of a password */
int checkPassword(char *pwd) {
    int len = strlen(pwd);
    int sc, dc, uc, lc;

    /* Count special characters, digits, and uppercase/lowercase letters */
    for (int i = 0; i < len; i++) {
        if (pwd[i] >= 'A' && pwd[i] <= 'Z')
            uc++;
        else if (pwd[i] >= 'a' && pwd[i] <= 'z')
            lc++;
        else if (pwd[i] >= '0' && pwd[i] <= '9')
            dc++;
        else
            sc++;
    }

    /* Check length and character types */
    if (len >= 8)
        len++;
    if (sc >= 1)
        sc++;
    if (dc >= 1)
        dc++;
    if (uc >= 1)
        uc++;
    if (lc >= 1)
        lc++;

    /* Check maximum number of special characters, digits, and uppercase/lowercase letters */
    if (sc > 1)
        sc = 1;
    if (dc > 1)
        dc = 1;
    if (uc > 1)
        uc = 1;
    if (lc > 1)
        lc = 1;

    /* Return the result of the strength check */
    return len * sc * dc * uc * lc;
}

int main() {
    char pwd[20];

    printf("Enter password: ");
    fgets(pwd, sizeof(pwd), stdin);

    /* Check the strength of the password */
    int strength = checkPassword(pwd);

    /* Print the result */
    if (strength == 0)
        printf("Weak password\n");
    else if (strength == 1)
        printf("Medium password\n");
    else if (strength == 2)
        printf("Strong password\n");
    else
        printf("Invalid password\n");

    return 0;
}