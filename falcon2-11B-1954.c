//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 32

int checkPassword(char password[]) {
    int length = strlen(password);
    int digits = 0;
    int uppercase = 0;
    int lowercase = 0;
    int special = 0;
    int i;

    for(i = 0; i < length; i++) {
        if(isdigit(password[i])) {
            digits++;
        } else if(isupper(password[i])) {
            uppercase++;
        } else if(islower(password[i])) {
            lowercase++;
        } else if(isalnum(password[i])) {
            special++;
        }
    }

    if(length > MAX_PASSWORD_LENGTH) {
        printf("Password length is too long. (max %d)\n", MAX_PASSWORD_LENGTH);
        return 0;
    }

    if(digits == 0) {
        printf("Password must contain at least one digit.\n");
        return 0;
    }

    if(uppercase == 0 || lowercase == 0) {
        printf("Password must contain at least one uppercase or lowercase character.\n");
        return 0;
    }

    if(special == 0) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }

    printf("Password strength: %d\n", (length + digits + uppercase + lowercase + special));
    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0';

    if(checkPassword(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}