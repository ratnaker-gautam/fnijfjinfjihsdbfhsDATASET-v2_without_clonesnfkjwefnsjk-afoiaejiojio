//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define UPPER_CASE_START 65
#define UPPER_CASE_END 90
#define LOWER_CASE_START 97
#define LOWER_CASE_END 122
#define DIGIT_START 48
#define DIGIT_END 57
#define SPECIAL_CHAR_START 33
#define SPECIAL_CHAR_END 47
#define TOTAL_SPECIAL_CHARS 15

// Function prototypes
void generatePassword(char *password);
void initializeRandomSeed();
char getRandomCharacter(int start, int end);
void addSpecialCharacters(char *password);
void ensurePasswordComplexity(char *password);

int main() {
    initializeRandomSeed();
    
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator
    memset(password, 0, sizeof(password)); // Clear the password buffer
    
    generatePassword(password);
    
    printf("Generated Secure Password: %s\n", password);
    
    return 0;
}

// Function to initialize random seed based on current time
void initializeRandomSeed() {
    srand((unsigned int)time(NULL));
}

// Function to generate the password using a mix of characters
void generatePassword(char *password) {
    int i;
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        if (i % 4 == 0) {
            password[i] = getRandomCharacter(UPPER_CASE_START, UPPER_CASE_END);
        } else if (i % 4 == 1) {
            password[i] = getRandomCharacter(LOWER_CASE_START, LOWER_CASE_END);
        } else if (i % 4 == 2) {
            password[i] = getRandomCharacter(DIGIT_START, DIGIT_END);
        } else {
            password[i] = getRandomCharacter(SPECIAL_CHAR_START, SPECIAL_CHAR_END);
        }
    }
    
    // Ensure the password contains at least one special character
    addSpecialCharacters(password);
    ensurePasswordComplexity(password);
}

// Function to get a random character within specified ASCII range
char getRandomCharacter(int start, int end) {
    return (char)(start + rand() % (end - start + 1));
}

// Function to add at least one special character to the password
void addSpecialCharacters(char *password) {
    // Random index where to place the special character
    int specialCharIndex = rand() % PASSWORD_LENGTH;
    char specialCharacters[TOTAL_SPECIAL_CHARS] = "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";
    
    password[specialCharIndex] = specialCharacters[rand() % TOTAL_SPECIAL_CHARS];
}

// Function to ensure that at least one of each character type is included
void ensurePasswordComplexity(char *password) {
    int upper = 0, lower = 0, digit = 0, special = 0;

    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] >= UPPER_CASE_START && password[i] <= UPPER_CASE_END)
            upper++;
        else if (password[i] >= LOWER_CASE_START && password[i] <= LOWER_CASE_END)
            lower++;
        else if (password[i] >= DIGIT_START && password[i] <= DIGIT_END)
            digit++;
        else if (strchr("!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~", password[i]) != NULL)
            special++;
    }

    // Replace types that are missing
    if (upper < 1) password[rand() % PASSWORD_LENGTH] = getRandomCharacter(UPPER_CASE_START, UPPER_CASE_END);
    if (lower < 1) password[rand() % PASSWORD_LENGTH] = getRandomCharacter(LOWER_CASE_START, LOWER_CASE_END);
    if (digit < 1) password[rand() % PASSWORD_LENGTH] = getRandomCharacter(DIGIT_START, DIGIT_END);
    if (special < 1) password[rand() % PASSWORD_LENGTH] = getRandomCharacter(SPECIAL_CHAR_START, SPECIAL_CHAR_END);
    
    // Shuffle the password
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
}