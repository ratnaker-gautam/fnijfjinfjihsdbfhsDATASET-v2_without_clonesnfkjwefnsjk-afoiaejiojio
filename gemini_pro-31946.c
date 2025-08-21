//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef unsigned long long int bigint;
typedef unsigned char byte;

bigint gcd(bigint a, bigint b) {
    if (a == 0) {
        return b;
    }
    return gcd(b % a, a);
}

bigint modpow(bigint base, bigint exponent, bigint mod) {
    if (exponent == 0) {
        return 1;
    }
    if (exponent == 1) {
        return base;
    }
    bigint result = modpow(base, exponent / 2, mod);
    result = (result * result) % mod;
    if (exponent % 2 == 1) {
        result = (result * base) % mod;
    }
    return result;
}

bigint find_modular_inverse(bigint a, bigint m) {
    bigint t0, t1, r0, r1, q, t, tmp;
    t0 = 0;
    t1 = 1;
    r0 = m;
    r1 = a;
    while (r1 != 0) {
        q = r0 / r1;
        tmp = r0 % r1;
        r0 = r1;
        r1 = tmp;
        tmp = t0;
        t0 = t1;
        t1 = tmp - q * t1;
    }
    if (r0 != 1) {
        return -1;
    }
    if (t0 < 0) {
        t0 += m;
    }
    return t0;
}

void encrypt(byte *message, int message_size, bigint e, bigint n, byte *encrypted_message) {
    bigint m = 0;
    bigint c = 0;
    for (int i = 0; i < message_size; i++) {
        m <<= 8;
        m |= message[i];
    }
    c = modpow(m, e, n);
    for (int i = 0; i < message_size; i++) {
        encrypted_message[i] = c >> (8 * (message_size - i - 1)) & 0xFF;
    }
}

void decrypt(byte *encrypted_message, int encrypted_message_size, bigint d, bigint n, byte *message) {
    bigint c = 0;
    bigint m = 0;
    for (int i = 0; i < encrypted_message_size; i++) {
        c <<= 8;
        c |= encrypted_message[i];
    }
    m = modpow(c, d, n);
    for (int i = 0; i < encrypted_message_size; i++) {
        message[i] = m >> (8 * (encrypted_message_size - i - 1)) & 0xFF;
    }
}

int main() {
    bigint p = 13;
    bigint q = 17;
    bigint n = p * q;
    bigint phi_n = (p - 1) * (q - 1);
    bigint e = 3;
    while (gcd(e, phi_n) != 1) {
        e++;
    }
    bigint d = find_modular_inverse(e, phi_n);
    byte message[] = "Hello, world!";
    int message_size = strlen(message);
    byte encrypted_message[message_size];
    encrypt(message, message_size, e, n, encrypted_message);
    byte decrypted_message[message_size];
    decrypt(encrypted_message, message_size, d, n, decrypted_message);
    printf("Original message: %s\n", message);
    printf("Encrypted message: ");
    for (int i = 0; i < message_size; i++) {
        printf("%02X", encrypted_message[i]);
    }
    printf("\nDecrypted message: %s\n", decrypted_message);
    return 0;
}