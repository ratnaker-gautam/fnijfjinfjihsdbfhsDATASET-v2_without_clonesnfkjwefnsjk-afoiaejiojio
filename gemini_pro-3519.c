//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the character set for the password
char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+";

// Get a random number between min and max
int get_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Generate a random password of the specified length
char *generate_password(int length) {
    char *password = malloc(length + 1);
    for (int i = 0; i < length; i++) {
        int index = get_random_number(0, strlen(charset) - 1);
        password[i] = charset[index];
    }
    password[length] = '\0';
    return password;
}

// Calculate the entropy of the password
double calculate_entropy(char *password) {
    int character_count[strlen(charset)];
    for (int i = 0; i < strlen(charset); i++) {
        character_count[i] = 0;
    }
    for (int i = 0; i < strlen(password); i++) {
        for (int j = 0; j < strlen(charset); j++) {
            if (password[i] == charset[j]) {
                character_count[j]++;
            }
        }
    }
    
    double entropy = 0;
    for (int i = 0; i < strlen(charset); i++) {
        double probability = (double)character_count[i] / strlen(password);
        if (probability > 0) {
            entropy += probability * log2(probability);
        }
    }
    return entropy;
}

// Print the password and its entropy
void print_password(char *password, double entropy) {
    printf("Password: %s\n", password);
    printf("Entropy: %.2f bits\n", entropy);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random password of length 10
    char *password = generate_password(10);

    // Calculate the entropy of the password
    double entropy = calculate_entropy(password);

    // Print the password and its entropy
    print_password(password, entropy);

    // Free the memory allocated for the password
    free(password);

    return 0;
}