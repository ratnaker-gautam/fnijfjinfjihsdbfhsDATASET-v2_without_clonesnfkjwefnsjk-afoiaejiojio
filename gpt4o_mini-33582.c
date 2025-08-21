//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 12

const char lower[] = "abcdefghijklmnopqrstuvwxyz";
const char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char digits[] = "0123456789";
const char specials[] = "!@#$%^&*()-_=+[]{};:,.<>?";

void generatePassword(char *password) {
    int i;
    int lower_len = strlen(lower);
    int upper_len = strlen(upper);
    int digits_len = strlen(digits);
    int specials_len = strlen(specials);
    
    // Ensure password includes at least one character from each category
    password[0] = lower[rand() % lower_len];
    password[1] = upper[rand() % upper_len];
    password[2] = digits[rand() % digits_len];
    password[3] = specials[rand() % specials_len];

    // Fill the remaining characters with random choices from all categories
    for (i = 4; i < PASSWORD_LENGTH; i++) {
        int category_choice = rand() % 4;
        switch (category_choice) {
            case 0:
                password[i] = lower[rand() % lower_len];
                break;
            case 1:
                password[i] = upper[rand() % upper_len];
                break;
            case 2:
                password[i] = digits[rand() % digits_len];
                break;
            case 3:
                password[i] = specials[rand() % specials_len];
                break;
        }
    }
    
    // Shuffle the password to mix the characters
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
    
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
}

void savePasswordToFile(const char *filename, const char *password) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    fprintf(file, "%s\n", password);
    fclose(file);
}

void promptForFilename(char *filename, size_t size) {
    printf("Enter the filename to save the password (e.g. passwords.txt): ");
    fgets(filename, size, stdin);
    filename[strcspn(filename, "\n")] = '\0'; // Remove newline character
}

int main() {
    char password[PASSWORD_LENGTH + 1]; // Extra byte for null terminator
    char filename[100];
    
    srand(time(NULL)); // Seed random number generator

    generatePassword(password);

    printf("Generated Password: %s\n", password);

    promptForFilename(filename, sizeof(filename));
    savePasswordToFile(filename, password);
    
    printf("Password saved to %s\n", filename);
    
    return 0;
}