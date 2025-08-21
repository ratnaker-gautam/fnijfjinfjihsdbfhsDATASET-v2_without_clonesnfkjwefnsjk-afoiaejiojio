//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Donald Knuth
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char *name;
    int (*func)(char *);
} Rule;

int has_uppercase(char *password) {
    int has_upper = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_upper = 1;
            break;
        }
    }
    return has_upper;
}

int has_lowercase(char *password) {
    int has_lower = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            has_lower = 1;
            break;
        }
    }
    return has_lower;
}

int has_number(char *password) {
    int has_num = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            has_num = 1;
            break;
        }
    }
    return has_num;
}

int has_special_char(char *password) {
    int has_spec = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            has_spec = 1;
            break;
        }
    }
    return has_spec;
}

int is_valid_password(char *password) {
    int has_upper = has_uppercase(password);
    int has_lower = has_lowercase(password);
    int has_num = has_number(password);
    int has_spec = has_special_char(password);

    if (strlen(password) < 8 ||!has_upper ||!has_lower ||!has_num ||!has_spec) {
        return 0;
    }

    return 1;
}

void print_rules() {
    printf("Password Strength Checker\n");
    printf("------------------------\n");
    printf("A strong password should have:\n");
    printf("- At least 8 characters\n");
    printf("- At least one uppercase letter\n");
    printf("- At least one lowercase letter\n");
    printf("- At least one number\n");
    printf("- At least one special character\n");
}

int main() {
    print_rules();

    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    if (is_valid_password(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak!\n");
    }

    return 0;
}