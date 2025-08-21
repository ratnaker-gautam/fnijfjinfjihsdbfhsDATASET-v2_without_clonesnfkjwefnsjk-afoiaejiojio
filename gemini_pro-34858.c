//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PUB_KEY "romeo_pub.key"
#define PRIV_KEY "juliet_priv.key"
#define BUF_SIZE 1024

typedef struct {
    unsigned long n;
    unsigned long e;
} PublicKey;

typedef struct {
    unsigned long n;
    unsigned long d;
} PrivateKey;

PrivateKey gen_priv_key(unsigned long p, unsigned long q) {
    unsigned long n = p * q;
    unsigned long phi_n = (p - 1) * (q - 1);
    unsigned long e = 65537; // Common choice for public exponent
    unsigned long d = 1;

    while ((d * e) % phi_n != 1) {
        d++;
    }

    return (PrivateKey) {n, d};
}

PublicKey gen_pub_key(PrivateKey priv_key) {
    return (PublicKey) {priv_key.n, 65537};
}

void save_key(const char* filename, const void* key, size_t key_size) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    fwrite(key, key_size, 1, file);
    fclose(file);
}

void load_key(const char* filename, void* key, size_t key_size) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    fread(key, key_size, 1, file);
    fclose(file);
}

unsigned long pow_mod(unsigned long base, unsigned long exponent, unsigned long modulus) {
    unsigned long result = 1;
    while (exponent) {
        if (exponent & 1) {
            result = (result * base) % modulus;
        }
        exponent >>= 1;
        base = (base * base) % modulus;
    }
    return result;
}

unsigned long encrypt(const PublicKey* pub_key, const char* message) {
    unsigned long m = strtoul(message, NULL, 10);
    return pow_mod(m, pub_key->e, pub_key->n);
}

char* decrypt(const PrivateKey* priv_key, unsigned long ciphertext) {
    unsigned long m = pow_mod(ciphertext, priv_key->d, priv_key->n);
    char* message = malloc(BUF_SIZE);
    sprintf(message, "%lu", m);
    return message;
}

int main() {
    // Generate Romeo and Juliet's keys
    srand(time(NULL));
    PrivateKey juliet_priv_key = gen_priv_key(29, 31);
    PublicKey romeo_pub_key = gen_pub_key(juliet_priv_key);

    // Save the keys to files
    save_key(PUB_KEY, &romeo_pub_key, sizeof(PublicKey));
    save_key(PRIV_KEY, &juliet_priv_key, sizeof(PrivateKey));

    // Load the keys from files
    PublicKey loaded_romeo_pub_key;
    PrivateKey loaded_juliet_priv_key;
    load_key(PUB_KEY, &loaded_romeo_pub_key, sizeof(PublicKey));
    load_key(PRIV_KEY, &loaded_juliet_priv_key, sizeof(PrivateKey));

    // Romeo sends Juliet a message
    char* message = "My dearest Juliet, I love thee with my whole heart.";
    unsigned long ciphertext = encrypt(&loaded_romeo_pub_key, message);

    // Juliet decrypts the message
    char* decrypted_message = decrypt(&loaded_juliet_priv_key, ciphertext);

    // Juliet responds to Romeo
    char* response = "My dearest Romeo, I love thee too.";
    unsigned long ciphertext2 = encrypt(&loaded_romeo_pub_key, response);

    // Romeo decrypts Juliet's response
    char* decrypted_response = decrypt(&loaded_juliet_priv_key, ciphertext2);

    // Romeo and Juliet live happily ever after
    printf("Romeo's message: %s\n", message);
    printf("Juliet's response: %s\n", response);

    return 0;
}