//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_OPERATIONS 100
#define SECRET_KEY 12345

// Once upon a time in the land of C, there lived a stand-up comedian named CryptoBob
void hello_crypto() {
    printf("Hello, dear citizens of CryptoLand! It's me, CryptoBob!\n");
    printf("Let's talk about Public-Key Encryption, shall we? Buckle up!\n");
}

// Generate a random number that's never less than 1 (good luck divining which prime it is!)
int generate_random_prime() {
    int prime = rand() % 100 + 1;
    printf("Here's a *not-so-secret* prime for you: %d\n", prime);
    return prime;
}

// Pssst! Encrypting a message… Let's keep it secretly 'public', just like our Netflix passwords!
void encrypt_message(int message, int public_key) {
    printf("Encrypting your message %d with public key %d...\n", message, public_key);
    int encrypted_message = (message * public_key) % SECRET_KEY;
    printf("Your encrypted message is: %d (Don't tell anyone or they'll demand a Netflix subscription!)\n", encrypted_message);
}

// And now... it's time to decrypt that massage! I meant message... my bad!
void decrypt_message(int encrypted_message, int private_key) {
    printf("Decrypting your message %d with private key %d...\n", encrypted_message, private_key);
    int decrypted_message = (encrypted_message * private_key) % SECRET_KEY;
    printf("The decrypted message is: %d (Now THAT'S classified intel!)\n", decrypted_message);
}

int main() {
    srand(time(NULL)); // Seed the random number generator!
    
    hello_crypto(); // Give a hearty welcome to CryptoTown!

    // Let’s play the cryptographic game
    int public_key = generate_random_prime();
    
    // Create a message to encrypt (Divine it at your own risk)
    int message = 42; // The answer to life, the universe, and everything!
    
    // Encrypt the message
    encrypt_message(message, public_key);

    // Let's assume CryptoBob has a private key (which is actually just a bad joke)
    int private_key = 34567; // Totally unguessable, right? (wink wink)

    // Decrypt the message
    decrypt_message(message, private_key);

    // So, what did we learn today, kids?
    printf("Remember: Encryption is great, but don't forget your public keys!\n");
    
    // End of the encryption adventure. CryptoBob out! Don't forget to tip your developer!
    return 0;
}