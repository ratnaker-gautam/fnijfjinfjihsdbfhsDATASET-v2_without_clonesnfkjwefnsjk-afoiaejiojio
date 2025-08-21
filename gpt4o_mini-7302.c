//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <ctype.h>

#define MIN_LENGTH 8

typedef struct {
    char password[256];
    int strength;
} PasswordInfo;

void *check_password_strength(void *arg) {
    PasswordInfo *info = (PasswordInfo *)arg;
    int length = strlen(info->password);
    
    // Initialize strength category
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    const char *special_chars = "!@#$%^&*()-_+=<>?";

    for (int i = 0; i < length; i++) {
        if (isupper(info->password[i])) has_upper = 1;
        else if (islower(info->password[i])) has_lower = 1;
        else if (isdigit(info->password[i])) has_digit = 1;
        else if (strchr(special_chars, info->password[i])) has_special = 1;
    }

    // Calculate strength
    info->strength = 0;

    if (length >= MIN_LENGTH) info->strength++;
    if (has_upper) info->strength++;
    if (has_lower) info->strength++;
    if (has_digit) info->strength++;
    if (has_special) info->strength++;

    return NULL;
}

void *get_user_input(void *arg) {
    PasswordInfo *info = (PasswordInfo *)arg;
    printf("Enter your password: ");
    // Read password input
    fgets(info->password, sizeof(info->password), stdin);
    
    // Remove newline character from the password
    info->password[strcspn(info->password, "\n")] = 0;
    return NULL;
}

void print_strength(int strength) {
    switch (strength) {
        case 0:
        case 1:
            printf("Password Strength: Very Weak\n");
            break;
        case 2:
            printf("Password Strength: Weak\n");
            break;
        case 3:
            printf("Password Strength: Moderate\n");
            break;
        case 4:
            printf("Password Strength: Strong\n");
            break;
        default:
            printf("Password Strength: Invalid\n");
    }
}

int main() {
    PasswordInfo info;
    pthread_t input_thread, check_thread;

    // Create a thread to retrieve user input
    pthread_create(&input_thread, NULL, get_user_input, &info);
    // Wait for user input to complete
    pthread_join(input_thread, NULL);

    // Create a separate thread to check password strength
    pthread_create(&check_thread, NULL, check_password_strength, &info);
    // Wait for strength check to complete
    pthread_join(check_thread, NULL);

    // Output the password strength
    print_strength(info.strength);

    return 0;
}