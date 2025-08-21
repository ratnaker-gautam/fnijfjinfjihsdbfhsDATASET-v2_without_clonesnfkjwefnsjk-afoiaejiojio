//Falcon2-11B DATASET v1.0 Category: Digital Watermarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define BLOCK_SIZE 128

// Define functions
void encode(char *plaintext, char *key, char *watermarked);
void decode(char *watermarked, char *key, char *plaintext);

int main(int argc, char *argv[]) {
    char plaintext[100];
    char key[10];
    char watermarked[100];
    int i;
    
    // Read plaintext from user
    printf("Enter plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);
    
    // Read key from user
    printf("Enter key: ");
    fgets(key, sizeof(key), stdin);
    
    // Encode plaintext using key
    encode(plaintext, key, watermarked);
    
    // Print watermarked text
    printf("Watermarked text: %s\n", watermarked);
    
    // Decode watermarked text using key
    decode(watermarked, key, plaintext);
    
    // Print decoded text
    printf("Decoded text: %s\n", plaintext);
    
    return 0;
}

// Encode plaintext using key
void encode(char *plaintext, char *key, char *watermarked) {
    int i, j;
    char block[BLOCK_SIZE];
    char watermarked_block[BLOCK_SIZE];
    
    // Initialize watermarked text with plaintext
    strcpy(watermarked, plaintext);
    
    // Iterate over each block of plaintext
    for (i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        // Read block from plaintext
        strncpy(block, plaintext + i, BLOCK_SIZE);
        
        // XOR each byte in the block with the corresponding byte in the key
        for (j = 0; j < BLOCK_SIZE; j++) {
            watermarked_block[j] = block[j] ^ key[j];
        }
        
        // Replace block in watermarked text with watermarked block
        strncpy(watermarked + i, watermarked_block, BLOCK_SIZE);
    }
}

// Decode watermarked text using key
void decode(char *watermarked, char *key, char *plaintext) {
    int i, j;
    char block[BLOCK_SIZE];
    char watermarked_block[BLOCK_SIZE];
    
    // Iterate over each block of watermarked text
    for (i = 0; i < strlen(watermarked); i += BLOCK_SIZE) {
        // Read block from watermarked text
        strncpy(block, watermarked + i, BLOCK_SIZE);
        
        // XOR each byte in the block with the corresponding byte in the key
        for (j = 0; j < BLOCK_SIZE; j++) {
            watermarked_block[j] = block[j] ^ key[j];
        }
        
        // Replace block in plaintext with watermarked block
        strncpy(plaintext + i, watermarked_block, BLOCK_SIZE);
    }
}