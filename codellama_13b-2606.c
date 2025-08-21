//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: romantic
#include <stdio.h>
#include <string.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 16

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int password_length;
    int i;
    int digit_count = 0;
    int upper_count = 0;
    int lower_count = 0;
    int special_count = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    password_length = strlen(password);

    for (i = 0; i < password_length; i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            digit_count++;
        } else if (password[i] >= 'A' && password[i] <= 'Z') {
            upper_count++;
        } else if (password[i] >= 'a' && password[i] <= 'z') {
            lower_count++;
        } else {
            special_count++;
        }
    }

    printf("Your password is ");
    if (password_length < MIN_PASSWORD_LENGTH) {
        printf("too short. ");
    } else {
        printf("long enough. ");
    }

    if (digit_count == 0) {
        printf("No digits found. ");
    } else {
        printf("%d digits found. ", digit_count);
    }

    if (upper_count == 0) {
        printf("No uppercase letters found. ");
    } else {
        printf("%d uppercase letters found. ", upper_count);
    }

    if (lower_count == 0) {
        printf("No lowercase letters found. ");
    } else {
        printf("%d lowercase letters found. ", lower_count);
    }

    if (special_count == 0) {
        printf("No special characters found.");
    } else {
        printf("%d special characters found.", special_count);
    }

    printf("\n");

    return 0;
}