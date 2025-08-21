//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: paranoid
// E.T. Phone Home: An Alien Linguistics Module

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Disclaimer: This module is designed to interpret obscure alien communications, not to promote paranoia.

// Define the secret alien language dictionary
static const char *alien_dict[] = {
    "ogloog", "human",
    "shloog", "hello",
    "floob", "friend",
    "mla", "water",
    "squa", "sky",
    "za", "sun",
    "ga", "moon",
    "poob", "food",
    "dweezle", "danger",
    "squirm", "love"
};

// Translate from alien to human language
char *alien_to_human(const char *alien_msg) {
    size_t word_count = sizeof(alien_dict) / sizeof(alien_dict[0]) / 2;
    char *human_msg = malloc(strlen(alien_msg) * 2); // Paranoia: allocate double the space for human language
    if (!human_msg) return NULL; // Code Red: Translation failure due to insufficient resources
    int i = 0;
    char *token = strtok(alien_msg, " ");
    while (token != NULL) {
        int found = 0;
        for (int j = 0; j < word_count; j++) {
            if (strcmp(token, alien_dict[j * 2]) == 0) {
                strcat(human_msg, alien_dict[j * 2 + 1]);
                strcat(human_msg, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(human_msg, "??? "); // Code Purple: Unrecognized alien word
        }
        token = strtok(NULL, " ");
    }
    return human_msg; // Mission accomplished: Return translated message
}

// Translate from human to alien language
char *human_to_alien(const char *human_msg) {
    size_t word_count = sizeof(alien_dict) / sizeof(alien_dict[0]) / 2;
    char *alien_msg = malloc(strlen(human_msg) * 2); // Paranoia: allocate double the space for alien language
    if (!alien_msg) return NULL; // Code Black: Translation failure due to insufficient resources
    int i = 0;
    char *token = strtok(human_msg, " ");
    while (token != NULL) {
        int found = 0;
        for (int j = 0; j < word_count; j++) {
            if (strcmp(token, alien_dict[j * 2 + 1]) == 0) {
                strcat(alien_msg, alien_dict[j * 2]);
                strcat(alien_msg, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(alien_msg, "??? "); // Code Indigo: Unrecognized human word
        }
        token = strtok(NULL, " ");
    }
    return alien_msg; // Mission accomplished: Return translated message
}

// Main function: The paranoia-fueled command center
int main() {
    // Initialize the communication channels
    char alien_msg[] = "ogloog shloog floob mla za"; // Incoming alien transmission
    char human_msg[] = "hello friend water sun"; // Outgoing human response

    // Engage cloaking device: Encrypt alien message
    char *encrypted_alien_msg = alien_to_human(alien_msg);
    if (!encrypted_alien_msg) {
        printf("Error: Encryption failed. Communication compromised.\n");
        exit(1); // Code Omega: Abort mission
    }
    printf("Encrypted Message: %s\n", encrypted_alien_msg);

    // Activate stealth mode: Decrypt human message
    char *decrypted_human_msg = human_to_alien(human_msg);
    if (!decrypted_human_msg) {
        printf("Error: Decryption failed. Communication compromised.\n");
        exit(1); // Code Omega: Abort mission
    }
    printf("Decrypted Message: %s\n", decrypted_human_msg);

    // Mission status: Await further instructions from central command
    return 0;
}