//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5
#define UPPERCASE_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define LOWERCASE_CHARS "abcdefghijklmnopqrstuvwxyz"
#define DIGITS "0123456789"
#define SPECIAL_CHARS "!@#$%^&*()-_=+[]{};:,.<>?/|"
#define CHARSET_LENGTH (sizeof(UPPERCASE_CHARS) - 1 + sizeof(LOWERCASE_CHARS) - 1 + sizeof(DIGITS) - 1 + sizeof(SPECIAL_CHARS) - 1)

char *generate_password() {
    static char password[PASSWORD_LENGTH + 1];
    const char *charset = UPPERCASE_CHARS LOWERCASE_CHARS DIGITS SPECIAL_CHARS;
    int i;
    
    // Ensure the password contains at least one of each character type
    password[0] = UPPERCASE_CHARS[rand() % strlen(UPPERCASE_CHARS)];
    password[1] = LOWERCASE_CHARS[rand() % strlen(LOWERCASE_CHARS)];
    password[2] = DIGITS[rand() % strlen(DIGITS)];
    password[3] = SPECIAL_CHARS[rand() % strlen(SPECIAL_CHARS)];
    
    // Fill the rest of the password
    for (i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = charset[rand() % (CHARSET_LENGTH)];
    }
    
    // Shuffle the password
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the password
    return password;
}

void generate_multiple_passwords(int count) {
    srand((unsigned int)time(NULL)); // Seed random number generator
    printf("Generated Passwords:\n");
    for (int i = 0; i < count; i++) {
        char *password = generate_password();
        printf("%d: %s\n", i + 1, password);
    }
}

int main() {
    int num_passwords = NUM_PASSWORDS;

    printf("C Secure Password Generator\n");
    printf("Generating %d secure passwords...\n", num_passwords);
    generate_multiple_passwords(num_passwords);
    
    return 0;
}