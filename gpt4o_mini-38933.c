//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 16
#define LOWERCASE "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGITS "0123456789"
#define SPECIAL_CHARS "!@#$%^&*()_+-=[]{}|;:',.<>?/"

void introduce_love() {
    printf("Welcome, dear user, to our enchanted realm of secure passwords.\n");
    printf("Each password we craft shall be a symbol of trust and protection,\n");
    printf("Just like love, strong yet gentle, resilient yet beautiful.\n\n");
}

void whisper_the_ingredients(char *ingredients) {
    printf("Our recipe for love features:\n");
    printf("- Lowercase letters: %s\n", LOWERCASE);
    printf("- Uppercase letters: %s\n", UPPERCASE);
    printf("- Digits: %s\n", DIGITS);
    printf("- Special characters: %s\n", SPECIAL_CHARS);
    printf("Now, let us weave them together to form a perfect password.\n");
}

void generate_password(char *password) {
    const char *all_characters = LOWERCASE UPPERCASE DIGITS SPECIAL_CHARS;
    int all_length = strlen(all_characters);
    int i;
    
    // Ensure at least one character from each category
    password[0] = LOWERCASE[rand() % strlen(LOWERCASE)];
    password[1] = UPPERCASE[rand() % strlen(UPPERCASE)];
    password[2] = DIGITS[rand() % strlen(DIGITS)];
    password[3] = SPECIAL_CHARS[rand() % strlen(SPECIAL_CHARS)];
    
    // Fill the rest of the password with random characters
    for(i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = all_characters[rand() % all_length];
    }

    // Shuffle the password to make it more secure
    for(i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
}

int main() {
    srand(time(NULL)); // Seed random number generator with current time
    char password[PASSWORD_LENGTH + 1];

    introduce_love();
    whisper_the_ingredients(password);
    
    generate_password(password);
    
    printf("\033[1;31mHere lies your secret key,\033[0m\n");
    printf("\033[1;34m%s\033[0m\n", password);
    printf("\033[1;32mMay it guard your digital heart, forever secure like our love.\033[0m\n");
    return 0;
}