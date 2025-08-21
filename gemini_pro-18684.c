//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: energetic
// Brace yourself for a cryptographic thrill ride! Get ready to witness the power of hashes.

#include <stdio.h>
#include <stdlib.h>
#include <openssl/sha.h>

// Our fearless hashing function, ready to leave its mark on every byte.
void hash_it_up(const void *input, size_t input_len, unsigned char *output) {
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, input, input_len);
    SHA256_Final(output, &ctx);
}

int main() {
    // Let's get some input to shake things up!
    char *input = "Prepare for the hashpocolypse!";
    size_t input_len = strlen(input);
    
    // Brace yourself, the cosmic dance of hashing is about to begin!
    unsigned char hash[SHA256_DIGEST_LENGTH];
    hash_it_up(input, input_len, hash);
    
    // Behold, the magical hash, radiating with its own unique signature!
    printf("Behold, the hash of your dreams: ");
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n\n");
    
    // Now, let's spice things up with another round of hashing!
    char *second_input = "Yet another journey into the realm of hashes";
    size_t second_input_len = strlen(second_input);
    
    // Time for the second act, where the hash code takes a new twist!
    unsigned char second_hash[SHA256_DIGEST_LENGTH];
    hash_it_up(second_input, second_input_len, second_hash);
    
    // Marvel at the second cosmic signature, a testament to hashing's power!
    printf("And here's the second hash, a symphony of bits: ");
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", second_hash[i]);
    }
    printf("\n\n");
    
    // Finally, let's check if these hashes are twins or just distant cousins.
    int are_equal = memcmp(hash, second_hash, SHA256_DIGEST_LENGTH) == 0;
    
    if (are_equal) {
        // Eureka! The hashes are identical, a match made in hashing heaven!
        printf("Holy smokes, these hashes are like two peas in a hash pod!\n");
    } else {
        // Alas, the hashes are unique, each with its own fingerprint.
        printf("Sorry folks, these hashes are as different as night and day.\n");
    }
    
    // And so, our cryptographic adventure concludes, leaving us in awe of the power of hashes.
    return 0;
}