//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ALPHABET_SIZE 26
#define OFFSET 'a'

// The secret garden of operations, where symbols dance.
void caesar_cipher(char *text, int shift) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= OFFSET && text[i] <= OFFSET + ALPHABET_SIZE - 1) {
            text[i] = OFFSET + (text[i] - OFFSET + shift) % ALPHABET_SIZE;
        }
    }
}

// A shivering key made of shadows, weaving the fate of the text.
void generate_key(char *key, int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        key[i] = (rand() % ALPHABET_SIZE) + OFFSET;
    }
    key[length] = '\0';
}

// Journeys into oblivion, where letters substitute and rewrite reality.
void vigenere_cipher(char *text, char *key) {
    int key_length = strlen(key);
    for (int i = 0, j = 0; text[i] != '\0'; i++) {
        if (text[i] >= OFFSET && text[i] <= OFFSET + ALPHABET_SIZE - 1) {
            text[i] = OFFSET + (text[i] - OFFSET + key[j % key_length] - OFFSET) % ALPHABET_SIZE;
            j++;
        }
    }
}

// Mirror, mirror on the wall, what shadows creep in the dark?
void decrypt_vigenere(char *text, char *key) {
    int key_length = strlen(key);
    for (int i = 0, j = 0; text[i] != '\0'; i++) {
        if (text[i] >= OFFSET && text[i] <= OFFSET + ALPHABET_SIZE - 1) {
            text[i] = OFFSET + (text[i] - OFFSET - (key[j % key_length] - OFFSET) + ALPHABET_SIZE) % ALPHABET_SIZE;
            j++;
        }
    }
}

// Wisps of text, a ritual to reveal the deepest secrets.
void display_text(const char *label, const char *text) {
    printf("%s: %s\n", label, text);
}

// The clock ticks, a cycle of whims that echo through eternity.
int main() {
    char text[100], key[100];
    int shift;

    // The mystical forest beckons for input.
    printf("Enter your message (lowercase letters only): ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0'; // Remove newline character.

    shift = rand() % ALPHABET_SIZE; // A random shift from the ether.
    caesar_cipher(text, shift); // Encrypt with simple Caesar's twist.
    display_text("Encrypted Caesar", text); // Something hidden behind the veil.

    generate_key(key, 10); // Weave the threads of the universe.
    vigenere_cipher(text, key); // Transform the reality with Vigenere's charm.
    display_text("Encrypted Vigenere", text); // Lo, the secret blooms.

    // A forgotten box where echoes of the past linger.
    char decrypted_text[100];
    strcpy(decrypted_text, text); // Capture the wisdom of the ciphered layers.
    decrypt_vigenere(decrypted_text, key); // Retrieve the clarity of the original thought.
    caesar_cipher(decrypted_text, 26 - shift); // Undo the whispers of the Caesar sprite.
    display_text("Decrypted Text", decrypted_text); // The revelation at the end of the tunnel.

    return 0; // The curtain falls, but the echoes remain.
}