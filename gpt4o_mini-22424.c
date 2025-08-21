//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define LOWERCASE "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGITS "0123456789"
#define SPECIAL_CHARS "!@#$%^&*()-_=+[]{};:,.<>?/~"

void generate_password(char *password, size_t length) {
    char pool[128];
    size_t pool_index = 0;

    // Ensure at least one of each type of character is included
    password[0] = LOWERCASE[rand() % strlen(LOWERCASE)];
    password[1] = UPPERCASE[rand() % strlen(UPPERCASE)];
    password[2] = DIGITS[rand() % strlen(DIGITS)];
    password[3] = SPECIAL_CHARS[rand() % strlen(SPECIAL_CHARS)];

    // Create the character pool for the remaining characters
    strcpy(pool, LOWERCASE);
    strcat(pool, UPPERCASE);
    strcat(pool, DIGITS);
    strcat(pool, SPECIAL_CHARS);
    
    pool_index = strlen(pool);

    // Fill the remaining length of the password
    for (size_t i = 4; i < length; ++i) {
        password[i] = pool[rand() % pool_index];
    }
    
    // Shuffle the password to avoid any predictable patterns
    for (size_t i = 0; i < length; ++i) {
        size_t j = rand() % length;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
    
    password[length] = '\0'; // Null-terminate the string
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char password[PASSWORD_LENGTH + 1];

    printf("Generated Password: ");
    generate_password(password, PASSWORD_LENGTH);
    printf("%s\n", password);

    return 0;
}