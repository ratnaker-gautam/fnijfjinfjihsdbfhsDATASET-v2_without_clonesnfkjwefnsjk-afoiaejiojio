//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: irregular
#include <stdio.h>         
#include <stdlib.h>       
#include <time.h>        
#include <string.h>      

#define PASSWORD_LENGTH 12   
#define NUM_SPECIAL_CHARS 10 
#define NUM_DIGITS 10 
#define NUM_UPPERCASE 26  
#define NUM_LOWERCASE 26  

// Special characters list
const char specialChars[NUM_SPECIAL_CHARS] = {'!', '@', '#', '$', '%', '^', '&', '*', '(', ')'};
const char digits[NUM_DIGITS] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
const char uppercase[NUM_UPPERCASE] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 
                                        'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 
                                        'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};
const char lowercase[NUM_LOWERCASE] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 
                                         'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 
                                         's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};

// Function to generate a random integer within a specified range
int randomInRange(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a secure password
void generateSecurePassword(char *password) {
    int i;
    // Ensure the password contains at least one of each character type
    password[0] = specialChars[randomInRange(0, NUM_SPECIAL_CHARS - 1)];
    password[1] = digits[randomInRange(0, NUM_DIGITS - 1)];
    password[2] = uppercase[randomInRange(0, NUM_UPPERCASE - 1)];
    password[3] = lowercase[randomInRange(0, NUM_LOWERCASE - 1)];
    
    // Fill the rest of the password with random characters from all categories
    for (i = 4; i < PASSWORD_LENGTH; i++) {
        int charType = randomInRange(0, 3); // 0 -> special, 1 -> digit, 2 -> uppercase, 3 -> lowercase
        switch (charType) {
            case 0:
                password[i] = specialChars[randomInRange(0, NUM_SPECIAL_CHARS - 1)];
                break;
            case 1:
                password[i] = digits[randomInRange(0, NUM_DIGITS - 1)];
                break;
            case 2:
                password[i] = uppercase[randomInRange(0, NUM_UPPERCASE - 1)];
                break;
            case 3:
                password[i] = lowercase[randomInRange(0, NUM_LOWERCASE - 1)];
                break;
        }
    }
    
    // Shuffle the password to ensure randomness
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        int j = randomInRange(0, PASSWORD_LENGTH - 1);
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
    
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
}

// Main function to run the password generator
int main() {
    srand(time(NULL)); // Seed the random number generator
    char password[PASSWORD_LENGTH + 1]; // Extra character for NULL terminator

    // Generate and print multiple secure passwords
    int numberOfPasswords = 5; // Specify how many passwords to generate
    printf("Generating %d secure passwords:\n", numberOfPasswords);

    for (int i = 0; i < numberOfPasswords; i++) {
        generateSecurePassword(password);
        printf("Password %d: %s\n", i + 1, password);
    }
    
    return 0; // Indicate successful run
}