//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Define the structure for holding public and private keys
typedef struct {
    int public_key;
    int private_key;
} key_pair;

// Function to generate random keys
void generate_keys(key_pair *keys) {
    srand(time(NULL));
    keys->public_key = rand() % 1000;
    keys->private_key = rand() % 1000;
}

// Function to encrypt the message using the public key
int encrypt(int message, int public_key) {
    return (message * public_key) % 1000;
}

// Function to decrypt the message using the private key
int decrypt(int encrypted_message, int private_key) {
    return (encrypted_message * private_key) % 1000;
}

// Function to be executed by the thread
void *encrypt_decrypt(void *arg) {
    key_pair *keys = (key_pair *) arg;
    int message = 123;

    // Encrypt the message using the public key
    int encrypted_message = encrypt(message, keys->public_key);

    // Decrypt the message using the private key
    int decrypted_message = decrypt(encrypted_message, keys->private_key);

    printf("Message: %d\n", message);
    printf("Encrypted Message: %d\n", encrypted_message);
    printf("Decrypted Message: %d\n", decrypted_message);

    return NULL;
}

// Main function
int main() {
    pthread_t thread_id;
    key_pair keys;

    // Generate random keys
    generate_keys(&keys);

    // Create a new thread
    pthread_create(&thread_id, NULL, encrypt_decrypt, &keys);

    // Join the thread
    pthread_join(thread_id, NULL);

    return 0;
}