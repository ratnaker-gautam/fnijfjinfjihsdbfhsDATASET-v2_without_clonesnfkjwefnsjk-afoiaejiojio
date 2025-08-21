//Falcon-180B DATASET v1.0 Category: Educational ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LEN 80

bool isValidName(char *name);
bool isValidEmail(char *email);
bool isValidPhone(char *phone);

int main() {
    char name[MAX_LEN];
    char email[MAX_LEN];
    char phone[MAX_LEN];

    printf("Enter your name: ");
    fgets(name, MAX_LEN, stdin);

    printf("Enter your email: ");
    fgets(email, MAX_LEN, stdin);

    printf("Enter your phone number: ");
    fgets(phone, MAX_LEN, stdin);

    if (isValidName(name) && isValidEmail(email) && isValidPhone(phone)) {
        printf("Thank you for submitting your information!\n");
    } else {
        printf("Invalid input. Please try again.\n");
    }

    return 0;
}

bool isValidName(char *name) {
    int len = strlen(name);

    if (len < 2 || len > MAX_LEN) {
        return false;
    }

    for (int i = 0; i < len; i++) {
        if (!isalpha(name[i])) {
            return false;
        }
    }

    return true;
}

bool isValidEmail(char *email) {
    int len = strlen(email);

    if (len < 5 || len > MAX_LEN) {
        return false;
    }

    char *at_pos = strchr(email, '@');

    if (at_pos == NULL || at_pos == email || at_pos == email + len - 1) {
        return false;
    }

    char *domain_pos = strchr(at_pos + 1, '.');

    if (domain_pos == NULL || domain_pos == at_pos + 1 || domain_pos == at_pos + len - 1) {
        return false;
    }

    return true;
}

bool isValidPhone(char *phone) {
    int len = strlen(phone);

    if (len < 10 || len > MAX_LEN) {
        return false;
    }

    for (int i = 0; i < len; i++) {
        if (!isdigit(phone[i])) {
            return false;
        }
    }

    return true;
}