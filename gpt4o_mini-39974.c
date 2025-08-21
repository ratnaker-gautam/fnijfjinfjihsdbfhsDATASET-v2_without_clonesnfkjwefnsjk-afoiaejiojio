//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

void print_hash(unsigned char hash[SHA256_DIGEST_LENGTH]) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

void hash_input(const char *input) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char*)input, strlen(input), hash);
    print_hash(hash);
}

void prompt_user_for_input(char *buffer, size_t size) {
    printf("Enter text to hash: ");
    fgets(buffer, size, stdin);
    
    // Removing the newline character if present
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

void handle_user_input() {
    char input[256];
    prompt_user_for_input(input, sizeof(input));
    
    printf("Hashing the input...\n");
    hash_input(input);
}

int main() {
    printf("SHA-256 Hash Generator\n");
    printf("-----------------------\n");
    
    while (1) {
        handle_user_input();
        
        char choice;
        printf("Do you want to hash another input? (y/n): ");
        scanf(" %c", &choice);
        while(getchar() != '\n'); // clear the input buffer
        if (choice != 'y') {
            break;
        }
    }
    
    printf("Thank you for using the SHA-256 Hash Generator!\n");
    return 0;
}