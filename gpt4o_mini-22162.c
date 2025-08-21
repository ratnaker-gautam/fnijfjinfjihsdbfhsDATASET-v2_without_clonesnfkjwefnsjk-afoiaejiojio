//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 256
#define BUFF_SIZE 1024

void print_happy_emoji() {
    printf("😃 Let's hash some fun!\n");
}

unsigned char * silly_hash(const char *input) {
    static unsigned char hash[HASH_SIZE];
    int length = strlen(input);
    int i, j;

    // Initialize hash with random nonsense
    for (i = 0; i < HASH_SIZE; i++) {
        hash[i] = rand() % 256;
    }

    // Mix up the nonsense with the input
    for (i = 0; i < length; i++) {
        for (j = 0; j < HASH_SIZE; j++) {
            hash[j] ^= (input[i] + j) % 256;
        }
    }

    return hash;
}

void print_hash(unsigned char *hash) {
    printf("Here's your silly hash (hexadecimal style): ");
    for (int i = 0; i < 16; i++) {  // Just give you 16 bytes of sillyness.
        printf("%02x", hash[i]);
    }
    printf("\n");
}

void request_input() {
    char buffer[BUFF_SIZE];

    printf("Give me something to hash (keep it PG, please): ");
    if (fgets(buffer, BUFF_SIZE, stdin) != NULL) {
        // Remove newline character from input
        buffer[strcspn(buffer, "\n")] = 0;

        unsigned char *hash = silly_hash(buffer);
        print_hash(hash);
        print_happy_emoji();
    } else {
        printf("Uh-oh! No input? That's not very funny...\n");
    }
}

int main() {
    // Let’s get this party started!
    printf("🎉 Welcome to the Silly Hash Party! 🎉\n");
    print_happy_emoji();
    
    // Seed the random number generator for max silliness
    srand((unsigned int)time(NULL));

    for (int i = 0; i < 3; i++) {
        request_input();
        printf("\nLet's do it again! 🤪\n");
    }

    printf("\n🎈 Thanks for joining the hashing fun! 🎈\n");
    return 0;
}