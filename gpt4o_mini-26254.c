//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 20
#define NUM_UPPERCASE 26
#define NUM_LOWERCASE 26
#define NUM_DIGITS 10
#define NUM_SYMBOLS 32

// Futuristic character sets
const char uppercase_letters[NUM_UPPERCASE] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char lowercase_letters[NUM_LOWERCASE] = "abcdefghijklmnopqrstuvwxyz";
const char digits[NUM_DIGITS] = "0123456789";
const char symbols[NUM_SYMBOLS] = "!@#$%^&*()-_=+[]{}|;:,.<>?/`~";

// Password structure to hold various components
typedef struct {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length;
} FuturisticPassword;

// Function prototypes
void generate_password(FuturisticPassword *pwd);
void display_password(const FuturisticPassword *pwd);
int is_strong_password(const FuturisticPassword *pwd);
void randomize_characters(char *target, const char *source, int num_chars);
void append_random_characters(char *target, const char *source, int total_length, int num_chars);

// Main function
int main() {
    srand(time(NULL));  // Seed the random number generator
    FuturisticPassword generated_password;
    
    printf("=== Futuristic Secure Password Generator ===\n");
    
    // Generate several passwords
    for (int i = 0; i < 5; i++) {
        generate_password(&generated_password);
        display_password(&generated_password);
        
        while (!is_strong_password(&generated_password)) {
            printf("Generated password is not strong enough, regenerating...\n");
            generate_password(&generated_password);
            display_password(&generated_password);
        }
    }
    
    printf("All passwords generated successfully and securely!\n");

    return 0;
}

// Function to generate a random password
void generate_password(FuturisticPassword *pwd) {
    pwd->length = rand() % (MAX_PASSWORD_LENGTH - 8) + 8; // Set minimum length to 8
    strcpy(pwd->password, "");
    
    // Generate at least one character from each category
    append_random_characters(pwd->password, uppercase_letters, NUM_UPPERCASE, 1);
    append_random_characters(pwd->password, lowercase_letters, NUM_LOWERCASE, 1);
    append_random_characters(pwd->password, digits, NUM_DIGITS, 1);
    append_random_characters(pwd->password, symbols, NUM_SYMBOLS, 1);
    
    // Fill the remaining length with random characters from all sets
    for (int i = 4; i < pwd->length; i++) {
        int random_choice = rand() % 4;
        if (random_choice == 0) {
            append_random_characters(pwd->password, uppercase_letters, NUM_UPPERCASE, 1);
        } else if (random_choice == 1) {
            append_random_characters(pwd->password, lowercase_letters, NUM_LOWERCASE, 1);
        } else if (random_choice == 2) {
            append_random_characters(pwd->password, digits, NUM_DIGITS, 1);
        } else {
            append_random_characters(pwd->password, symbols, NUM_SYMBOLS, 1);
        }
    }
    
    // Randomly shuffle the password
    for (int i = 0; i < pwd->length; i++) {
        int j = rand() % pwd->length;
        char temp = pwd->password[i];
        pwd->password[i] = pwd->password[j];
        pwd->password[j] = temp;
    }
    
    // Null terminate the password
    pwd->password[pwd->length] = '\0';
}

// Function to display the generated password
void display_password(const FuturisticPassword *pwd) {
    printf("Generated Password: %s (Length: %d)\n", pwd->password, pwd->length);
}

// Function to check if a password is strong
int is_strong_password(const FuturisticPassword *pwd) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_symbol = 0;

    for (int i = 0; i < pwd->length; i++) {
        if (pwd->password[i] >= 'A' && pwd->password[i] <= 'Z') has_upper = 1;
        if (pwd->password[i] >= 'a' && pwd->password[i] <= 'z') has_lower = 1;
        if (pwd->password[i] >= '0' && pwd->password[i] <= '9') has_digit = 1;
        if (strchr(symbols, pwd->password[i])) has_symbol = 1;
    }

    // A strong password must have at least one of each character type
    return has_upper && has_lower && has_digit && has_symbol;
}

// Function to append random characters from a source array
void append_random_characters(char *target, const char *source, int total_length, int num_chars) {
    for (int i = 0; i < num_chars; i++) {
        target[strlen(target)] = source[rand() % total_length];
    }
}