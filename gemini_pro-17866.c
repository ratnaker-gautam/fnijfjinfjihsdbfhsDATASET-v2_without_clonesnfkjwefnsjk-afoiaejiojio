//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/bn.h>

// Calculate the modular exponentiation of a given base and exponent, with respect to a given modulus
BIGNUM *mod_exp(BIGNUM *base, BIGNUM *exponent, BIGNUM *modulus) {
    BIGNUM *result = BN_new();
    BN_mod_exp(result, base, exponent, modulus, BN_CTX_new());
    return result;
}

// Generate a random prime number of a given bit length
BIGNUM *generate_prime(int bit_length) {
    BIGNUM *prime = BN_new();
    BN_generate_prime_ex(prime, bit_length, 0, NULL, NULL, NULL);
    return prime;
}

// Generate a public key from a given private key and modulus
void generate_public_key(BIGNUM *private_key, BIGNUM *modulus, BIGNUM *public_key) {
    BN_copy(public_key, mod_exp(private_key, BN_value_one(), modulus));
}

// Encrypt a message using the given public key and modulus
BIGNUM *encrypt_message(BIGNUM *message, BIGNUM *public_key, BIGNUM *modulus) {
    return mod_exp(message, public_key, modulus);
}

// Decrypt a message using the given private key and modulus
BIGNUM *decrypt_message(BIGNUM *encrypted_message, BIGNUM *private_key, BIGNUM *modulus) {
    return mod_exp(encrypted_message, private_key, modulus);
}

int main() {
    // Generate a random prime number for the modulus
    BIGNUM *modulus = generate_prime(1024);

    // Generate a random prime number for the private key
    BIGNUM *private_key = generate_prime(512);

    // Generate the public key from the private key and modulus
    BIGNUM *public_key = BN_new();
    generate_public_key(private_key, modulus, public_key);

    // Encrypt a message using the public key and modulus
    BIGNUM *message = BN_new();
    BN_set_word(message, 12345);
    BIGNUM *encrypted_message = encrypt_message(message, public_key, modulus);

    // Decrypt the message using the private key and modulus
    BIGNUM *decrypted_message = decrypt_message(encrypted_message, private_key, modulus);

    // Print the original and decrypted messages
    printf("Original message: %s\n", BN_bn2dec(message));
    printf("Decrypted message: %s\n", BN_bn2dec(decrypted_message));

    // Free the allocated memory
    BN_free(modulus);
    BN_free(private_key);
    BN_free(public_key);
    BN_free(message);
    BN_free(encrypted_message);
    BN_free(decrypted_message);

    return 0;
}