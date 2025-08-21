//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Meet the original twister, no coincidence here.
char *seed[] = {
    "Montague", "Capulet",
    "Rosencrantz", "Guildenstern",
    "Hamlet", "Ophelia",
    "Polonius", "Laertes",
    "Gertrude", "Claudius",
};

// **Encryption:**
// **Step 1:** Pick a random seed from the array above.
void initialize() {
    srand(time(NULL));
    int seed_index = rand() % (sizeof(seed) / sizeof(char *));
    printf("Encrypting with the sacred seed word: %s\n", seed[seed_index]);
}

// **Step 2:** Apply the mighty Shift Caesar cipher.
char encrypt_char(char c, int shift) {
    if (c >= 'A' && c <= 'Z')
        return (c - 'A' + shift) % 26 + 'A';
    else if (c >= 'a' && c <= 'z')
        return (c - 'a' + shift) % 26 + 'a';
    else
        return c;
}

// **Step 3:** Scramble the message with the seed's length as the key.
char *encrypt_string(char *message, int seed_length) {
    char *encrypted_message = malloc(strlen(message) + 1);
    for (int i = 0; i < strlen(message); i++) {
        encrypted_message[i] = encrypt_char(message[i], seed_length % 26);
    }
    encrypted_message[strlen(message)] = '\0';
    return encrypted_message;
}

// **Decryption:**
// **Step 1:** The same bloody seed has to be used here!
void decrypt_initialize(char *seed_word) {
    int seed_index;
    for (int i = 0; i < sizeof(seed) / sizeof(char *); i++) {
        if (strcmp(seed_word, seed[i]) == 0) {
            seed_index = i;
            break;
        }
    }
    printf("Decrypting with the seed word: %s\n", seed_word);
    srand(seed_index);
}

// **Step 2:** Caesar's legacy undone, shift back.
char decrypt_char(char c, int shift) {
    if (c >= 'A' && c <= 'Z')
        return (c - 'A' - shift + 26) % 26 + 'A';
    else if (c >= 'a' && c <= 'z')
        return (c - 'a' - shift + 26) % 26 + 'a';
    else
        return c;
}

// **Step 3:** Un-scramble the message, using the seed's length again.
char *decrypt_string(char *encrypted_message, int seed_length) {
    char *decrypted_message = malloc(strlen(encrypted_message) + 1);
    for (int i = 0; i < strlen(encrypted_message); i++) {
        decrypted_message[i] = decrypt_char(encrypted_message[i], seed_length % 26);
    }
    decrypted_message[strlen(encrypted_message)] = '\0';
    return decrypted_message;
}

// **The Grand Finale:**
int main() {
    char message[] = "Here's a secret message, my lord.";
    printf("Original Message: %s\n\n", message);

    initialize();
    char *encrypted_message = encrypt_string(message, strlen(seed[rand() % (sizeof(seed) / sizeof(char *))]));
    printf("Encrypted Message: %s\n", encrypted_message);

    char *seed_word;
    printf("\nPlease enter the seed word used for encryption: ");
    scanf(" %s", seed_word);
    decrypt_initialize(seed_word);

    char *decrypted_message = decrypt_string(encrypted_message, strlen(seed_word));
    printf("Decrypted Message: %s\n", decrypted_message);

    return 0;
}