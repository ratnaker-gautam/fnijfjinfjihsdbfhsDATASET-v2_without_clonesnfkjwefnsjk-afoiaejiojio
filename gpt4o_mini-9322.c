//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define HASH_SIZE 16 // Size in bytes
#define INPUT_SIZE 256 // Maximum input size

// Function to perform a left rotate operation
unsigned int left_rotate(unsigned int val, int bits) {
    return (val << bits) | (val >> (32 - bits));
}

// Simple hashing function demonstrating MD5 principles
void simple_md5(const char *input, unsigned char output[HASH_SIZE]) {
    unsigned int a = 0x67452301;
    unsigned int b = 0xEFCDAB89;
    unsigned int c = 0x98BADCFE;
    unsigned int d = 0x10325476;

    unsigned int k[] = {
        0xD76AA478, 0xE8C7B756, 0x242070DB, 0xC1BDCEEE, 
        0xF57C0FAF, 0x4787C62A, 0xA8304613, 0xFD469501,
        0x698098D8, 0x8B44F7AF, 0xFFFF5BB1, 0x895CD7BE, 
        0x6B901122, 0xFD987193, 0xA679438E, 0x49B40821
    };

    int shifts[] = {
        7, 12, 17, 22, 
        7, 12, 17, 22, 
        7, 12, 17, 22, 
        7, 12, 17, 22
    };
    
    // Append padding to the message
    unsigned char padded_input[INPUT_SIZE + 64];
    size_t len = strlen(input);
    memcpy(padded_input, input, len);
    padded_input[len] = 0x80; // Append a '1' bit
    memset(padded_input + len + 1, 0, INPUT_SIZE - len - 1); // Pad the zeros

    // Append length of original message in bits (64-bit)
    unsigned long long total_bits = len * 8;
    memcpy(padded_input + INPUT_SIZE, &total_bits, sizeof(total_bits));

    // Process the input in 512-bit chunks
    for (size_t i = 0; i < (len + 64) / 64; i++) {
        unsigned int f, g, temp;
        unsigned int w[16];

        // Break chunk into sixteen 32-bit words
        memcpy(w, padded_input + i * 64, 64);
        
        a = 0x67452301;
        b = 0xEFCDAB89;
        c = 0x98BADCFE;
        d = 0x10325476;

        for (int j = 0; j < 64; j++) {
            if (j < 16) {
                f = (b & c) | (~b & d);
                g = j;
            } else if (j < 32) {
                f = (d & b) | (~d & c);
                g = (5 * j + 1) % 16;
            } else if (j < 48) {
                f = b ^ c ^ d;
                g = (3 * j + 5) % 16;
            } else {
                f = c ^ (b | ~d);
                g = (7 * j) % 16;
            }

            temp = d;
            d = c;
            c = b;
            b += left_rotate(a + f + k[j] + w[g], shifts[j % 4]);
            a = temp;
        }

        // Add the compressed chunk to the current hash value
        a += 0x67452301;
        b += 0xEFCDAB89;
        c += 0x98BADCFE;
        d += 0x10325476;
    }

    // Output the final hash value
    memcpy(output, &a, 4);
    memcpy(output + 4, &b, 4);
    memcpy(output + 8, &c, 4);
    memcpy(output + 12, &d, 4);
}

// Main function to execute the hash function
int main() {
    char input[INPUT_SIZE];
    unsigned char hash[HASH_SIZE];

    printf("Enter the string to hash: ");
    fgets(input, INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline character

    simple_md5(input, hash);

    // Print the resulting hash
    printf("Hash: ");
    for(int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
    
    return 0;
}