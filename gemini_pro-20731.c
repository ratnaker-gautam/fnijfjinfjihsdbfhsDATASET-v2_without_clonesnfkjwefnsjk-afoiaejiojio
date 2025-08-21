//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

int main()
{
    // Let's get our hands dirty with some cryptography!

    // We'll be using a SHA-256 hash function, which is like a magic spell that turns a message into a unique fingerprint.

    // First, let's create a message that we want to hash.
    char *message = "Hello, world!";

    // Now, let's create a buffer to store the hashed message.
    unsigned char hashed_message[SHA256_DIGEST_LENGTH];

    // Time to cast our magic spell!
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, message, strlen(message));
    SHA256_Final(hashed_message, &ctx);

    // Let's see the outcome of our magic spell.
    printf("Original message: %s\n", message);
    printf("Hashed message:\n");
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++)
    {
        printf("%02x", hashed_message[i]);
    }
    printf("\n");

    // Now, let's try a different message to see the magic in action.
    char *new_message = "Hello, moon!";

    // Let's cast our magic spell again!
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, new_message, strlen(new_message));
    SHA256_Final(hashed_message, &ctx);

    // Behold the new hashed message!
    printf("New message: %s\n", new_message);
    printf("Hashed message:\n");
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++)
    {
        printf("%02x", hashed_message[i]);
    }
    printf("\n");

    // Wait, what happened? The hashed messages are different!
    // That's because even a tiny change in the message results in a completely different hash.

    // Cryptographic hash functions are essential for secure communication, digital signatures, and many other applications.
    // They ensure that messages remain intact and unaltered, protecting us from malicious attempts to corrupt data.

    // Now, you know a secret: how to create a unique fingerprint for any message!

    return 0;
}