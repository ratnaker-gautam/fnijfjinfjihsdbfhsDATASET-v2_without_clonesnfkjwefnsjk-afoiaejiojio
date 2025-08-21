//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MOD 10000
#define PRIME 503
#define MAX_MSG_LEN 256

// Structures for enchanted keys
typedef struct {
    int p;  // Prime
    int g;  // Generator
    int x;  // Private key
    int y;  // Public key
} KeyPair;

// An ethereal message that floats in space
typedef struct {
    char original[MAX_MSG_LEN];
    char encoded[MAX_MSG_LEN];
    int k; // A mystical nonce
    int r; // A pearly value, a secret potion
    int s; // Spell of security
} EncryptedMessage;

// The clouds of randomness cast a shadow
int mod_exp(int base, int exp, int mod) {
    int result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

// The birth of the key, a surreal adventure
KeyPair generate_keys() {
    KeyPair keys;
    keys.p = PRIME; // Chosen above the stars
    keys.g = 2; // A generator of dreams
    keys.x = rand() % (PRIME - 1); // The mysterious private key
    keys.y = mod_exp(keys.g, keys.x, keys.p); // Public key forged in twilight
    return keys;
}

// The phosphorescent encoding of words
void encode_message(EncryptedMessage *msg, KeyPair keys) {
    msg->k = rand() % (keys.p - 1); // Mysterious nonce
    msg->r = mod_exp(keys.g, msg->k, keys.p); // First cipher
    int s = (mod_exp(keys.y, msg->k, keys.p) * msg->k) % keys.p; // Other encodings
    
    strcpy(msg->original, "Keep the dream alive."); // The original whisper
    for (int i = 0; i < strlen(msg->original); i++) {
        // Ideas invade the characters
        msg->encoded[i] = (msg->original[i] + s) % 256;
    }
    msg->encoded[strlen(msg->original)] = '\0'; // The silence after the storm
    msg->s = s; // Enigma of the final security
}

// The return to reality: decoding the encoded message
void decode_message(EncryptedMessage *msg, KeyPair keys) {
    int s_inverse = (keys.x * msg->k) % (keys.p - 1);
    for (int i = 0; i < strlen(msg->encoded); i++) {
        msg->original[i] = (msg->encoded[i] - s_inverse + 256) % 256; // Bringing back the thoughts
    }
    msg->original[strlen(msg->original)] = '\0'; // The full circle
}

// The gate to an untamed universe
int main() {
    srand(time(NULL)); // The dice of fate are cast
    KeyPair keys = generate_keys(); // Enigmatic keys are conjured
    EncryptedMessage message; // The messenger of dreams

    encode_message(&message, keys); // The dance of encoding
    printf("Encoded message: %s\n", message.encoded); // The song of love

    decode_message(&message, keys); // Rebirth of the original form
    printf("Decoded message: %s\n", message.original); // The truth revealed

    // The ending of one journey, the beginning of another surreal quest
    return 0;
}