//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define CHARSET "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+"
#define CHARSET_SIZE (sizeof(CHARSET) - 1)

void generate_password(char *password, int length) {
    for (int i = 0; i < length; i++) {
        password[i] = CHARSET[rand() % CHARSET_SIZE];
    }
    password[length] = '\0';
}

int is_secure_password(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') has_upper = 1;
        else if (password[i] >= 'a' && password[i] <= 'z') has_lower = 1;
        else if (password[i] >= '0' && password[i] <= '9') has_digit = 1;
        else if (strchr("!@#$%^&*()_+", password[i])) has_special = 1;
    }

    return has_upper && has_lower && has_digit && has_special;
}

int main() {
    srand(time(0)); // Seed the random number generator
    char password[PASSWORD_LENGTH + 1]; // +1 for null-terminator
    int attempts = 0;

    printf("Secure Password Generator\n");
    printf("--------------------------\n");
    
    do {
        generate_password(password, PASSWORD_LENGTH);
        attempts++;
        
        if (is_secure_password(password)) {
            printf("Generated Password: %s\n", password);
            printf("Password is secure after %d attempts!\n", attempts);
            break;
        } else {
            printf("Generated Password: %s - Not secure, regenerating...\n", password);
        }
    } while(1);

    // Optional: Store the password in a file
    FILE *file = fopen("secure_passwords.txt", "a");
    if (file) {
        fprintf(file, "Generated Password: %s\n", password);
        fclose(file);
        printf("Password saved to secure_passwords.txt\n");
    } else {
        printf("Error opening file to save password!\n");
    }

    return 0;
}