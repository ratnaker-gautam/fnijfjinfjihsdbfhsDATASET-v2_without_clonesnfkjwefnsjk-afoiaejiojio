//Falcon2-11B DATASET v1.0 Category: Cryptographic hash function ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

// Function to calculate MD5 hash
void md5_hash(char *str, char *hash) {
    // MD5 initialization
    uint32_t md[4];
    memset(md, 0, sizeof(md));
    
    // Convert string to hex
    uint32_t len = strlen(str);
    for (int i = 0; i < len; i++) {
        md[0] += (str[i] << 16);
        md[1] += (str[i] << 8);
        md[2] += (str[i] << 0);
    }
    
    // MD5 round 1
    uint32_t a = md[0];
    uint32_t b = md[1];
    uint32_t c = md[2];
    uint32_t d = md[3];
    md[0] = a + 0x5a827999 + (b & c);
    md[1] = b + c + d + 0x6ed9eba1;
    md[2] = d + (a & b);
    md[3] = a + b + c + d;
    
    // MD5 round 2
    uint32_t e = md[0];
    uint32_t f = md[1];
    uint32_t g = md[2];
    uint32_t h = md[3];
    md[0] = e + 0x8f1bbcdc + (f & g);
    md[1] = f + g + h + 0xca62c1d6;
    md[2] = h + (e & f);
    md[3] = e + f + g + h;
    
    // MD5 round 3
    uint32_t i = md[0];
    uint32_t j = md[1];
    uint32_t k = md[2];
    uint32_t l = md[3];
    md[0] = i + 0xd76aa478 + (j & k);
    md[1] = j + k + l + 0xe8c7b756;
    md[2] = l + (i & j);
    md[3] = i + j + k + l;
    
    // MD5 round 4
    uint32_t m = md[0];
    uint32_t n = md[1];
    uint32_t o = md[2];
    uint32_t p = md[3];
    md[0] = m + 0x242070db + (n & o);
    md[1] = n + o + p + 0xc1bdceee;
    md[2] = p + (m & n);
    md[3] = m + n + o + p;
    
    // MD5 finalization
    uint32_t q = md[0];
    uint32_t r = md[1];
    uint32_t s = md[2];
    uint32_t t = md[3];
    md[0] = q + 0x5c4dff9c + (r & s);
    md[1] = r + s + t + 0x4d8e1a4f;
    md[2] = t + (q & r);
    md[3] = q + r + s + t;
    
    // Convert back to hex
    for (int i = 0; i < 4; i++) {
        sprintf(hash + (i * 2), "%02x", md[i]);
    }
}

int main() {
    char str[1024];
    char hash[33];
    
    // Get user input
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);
    
    // Calculate MD5 hash
    md5_hash(str, hash);
    
    // Print hash
    printf("MD5 hash: %s\n", hash);
    
    return 0;
}