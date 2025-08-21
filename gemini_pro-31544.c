//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// "Statistical Style" Encryption Algorithm
//
// This algorithm uses statistical properties of the input text to generate
// a keystream. The keystream is then used to encrypt the input text.
//
// The statistical properties used are:
//
// - The frequency of occurrence of each character in the input text.
// - The average length of words in the input text.
// - The average number of sentences in the input text.

// Function to generate the keystream.
unsigned char *generate_keystream(const char *input_text) {
    // Calculate the frequency of occurrence of each character in the input text.
    int char_freq[256];
    for (int i = 0; i < 256; i++) {
        char_freq[i] = 0;
    }
    for (int i = 0; i < strlen(input_text); i++) {
        char_freq[input_text[i]]++;
    }

    // Calculate the average length of words in the input text.
    int word_count = 0;
    int word_len = 0;
    for (int i = 0; i < strlen(input_text); i++) {
        if (input_text[i] == ' ') {
            word_count++;
            word_len = 0;
        } else {
            word_len++;
        }
    }
    int avg_word_len = word_len / word_count;

    // Calculate the average number of sentences in the input text.
    int sentence_count = 0;
    for (int i = 0; i < strlen(input_text); i++) {
        if (input_text[i] == '.' || input_text[i] == '?' || input_text[i] == '!') {
            sentence_count++;
        }
    }
    int avg_sentence_len = strlen(input_text) / sentence_count;

    // Generate the keystream.
    unsigned char *keystream = malloc(strlen(input_text));
    for (int i = 0; i < strlen(input_text); i++) {
        keystream[i] = char_freq[input_text[i]] * avg_word_len * avg_sentence_len;
    }

    return keystream;
}

// Function to encrypt the input text.
char *encrypt_text(const char *input_text, unsigned char *keystream) {
    char *encrypted_text = malloc(strlen(input_text));
    for (int i = 0; i < strlen(input_text); i++) {
        encrypted_text[i] = input_text[i] ^ keystream[i];
    }

    return encrypted_text;
}

// Main function.
int main() {
    // Get the input text from the user.
    char input_text[1024];
    printf("Enter the text to be encrypted: ");
    fgets(input_text, 1024, stdin);

    // Generate the keystream.
    unsigned char *keystream = generate_keystream(input_text);

    // Encrypt the input text.
    char *encrypted_text = encrypt_text(input_text, keystream);

    // Print the encrypted text.
    printf("Encrypted text: %s", encrypted_text);

    return 0;
}