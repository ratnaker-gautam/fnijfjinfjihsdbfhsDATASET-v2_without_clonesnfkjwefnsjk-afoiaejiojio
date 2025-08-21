//Falcon2-11B DATASET v1.0 Category: Secure Password Generator ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Function to generate a random password
char* generate_password(int length) {
    char* password = (char*)malloc(length + 1);
    if (!password) {
        return NULL;
    }
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        password[i] = 'a' + (rand() % 26);
    }
    password[length] = '\0';
    return password;
}

// Function to check if a password is secure
bool is_secure_password(char* password) {
    int length = strlen(password);
    int count_lower = 0;
    int count_upper = 0;
    int count_digit = 0;
    int count_special = 0;
    
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            count_upper++;
        }
        else if (islower(password[i])) {
            count_lower++;
        }
        else if (isdigit(password[i])) {
            count_digit++;
        }
        else if (isalnum(password[i])) {
            count_special++;
        }
    }
    
    if (count_lower >= 1 && count_upper >= 1 && count_digit >= 1 && count_special >= 1) {
        return true;
    }
    else {
        return false;
    }
}

// Main function
int main() {
    int length = 10;
    char* password = generate_password(length);
    if (password) {
        if (is_secure_password(password)) {
            printf("Secure Password: %s\n", password);
        }
        else {
            free(password);
            password = NULL;
            printf("Password is not secure\n");
        }
    }
    else {
        printf("Memory allocation failed\n");
    }
    return 0;
}