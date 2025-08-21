//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define LOWERCASE "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGITS "0123456789"
#define SPECIAL "!?@#$%^&*()_-+=<>"
#define TOTAL_CHARACTERS (sizeof(LOWERCASE) - 1 + sizeof(UPPERCASE) - 1 + sizeof(DIGITS) - 1 + sizeof(SPECIAL) - 1)

// Function to create a secure password
void generate_password(char *password) {
    srand(time(NULL));

    // Ensuring the presence of different character types
    password[0] = LOWERCASE[rand() % (sizeof(LOWERCASE) - 1)];
    password[1] = UPPERCASE[rand() % (sizeof(UPPERCASE) - 1)];
    password[2] = DIGITS[rand() % (sizeof(DIGITS) - 1)];
    password[3] = SPECIAL[rand() % (sizeof(SPECIAL) - 1)];

    // Fill the rest of the password length with random characters
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        int rand_type = rand() % 4; // Choose from lowercase, uppercase, digits, or special
        switch (rand_type) {
            case 0:
                password[i] = LOWERCASE[rand() % (sizeof(LOWERCASE) - 1)];
                break;
            case 1:
                password[i] = UPPERCASE[rand() % (sizeof(UPPERCASE) - 1)];
                break;
            case 2:
                password[i] = DIGITS[rand() % (sizeof(DIGITS) - 1)];
                break;
            case 3:
                password[i] = SPECIAL[rand() % (sizeof(SPECIAL) - 1)];
                break;
        }
    }

    // Shuffle the password for randomness
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int r = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[r];
        password[r] = temp;
    }
    
    // Null terminate the password string
    password[PASSWORD_LENGTH] = '\0';
}

// The grand quest interface
void print_instructions() {
    printf("====================================\n");
    printf("   Welcome, Brave Knight!\n");
    printf("   To Generate a Secure Password\n");
    printf("====================================\n");
    printf("You are to call upon the ancient power\n");
    printf("and summon a password worthy of your valor.\n");
    printf("It shall contain a mix of:\n");
    printf("- Lowercase letters of the realm\n");
    printf("- Uppercase letters of the lords\n");
    printf("- The digits from the scrolls of knowledge\n");
    printf("- And mysterious symbols, guardians of the vaults\n");
    printf("Your quest awaits! Press 'Enter' to proceed.\n");
    getchar();
}

int main() {
    char password[PASSWORD_LENGTH + 1];

    print_instructions();
    printf("Gathering the magic...\n");

    generate_password(password);

    printf("Thy secure password hath been conjured:\n");
    printf("%s\n", password);

    printf("Use this password to protect thy treasures!\n");
    return 0;
}