//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdint.h>

// A noble hash function - The Knight's Hash
uint32_t knighthash(const char *message) {
    uint32_t hash = 0;
    size_t length = strlen(message);
    
    for (size_t i = 0; i < length; i++) {
        hash = (hash * 31) + (uint32_t)message[i];
    }
    return hash;
}

// A scribe's parchment
void save_to_parchment(const char *filename, const char *message, uint32_t hash_value) {
    FILE *parchment = fopen(filename, "a");
    if (parchment) {
        fprintf(parchment, "Message: %s\nHash: %u\n\n", message, hash_value);
        fclose(parchment);
    } else {
        printf("Oh dear! The parchment could not be found!\n");
    }
}

// The townsfolk gather for the feast
void feast_for_hashing() {
    printf("\nHear ye, hear ye! Welcome to the grand feast of hashing!\n");
    printf("Gather 'round noble souls, for today we shall unveil the secrets of the Knight's Hash!\n");
}

// The King's decree
void display_decree() {
    printf("\nBy the order of His Majesty, the hash function shall bring forth the integrity of our messages!\n");
    printf("Once a message is cast into the void, it shall return as a unique mark of existence.\n");
}

// The fate of the message
int main() {
    feast_for_hashing();
    display_decree();

    char message[256];  // The bard’s scroll for messages
    uint32_t hash_value;

    printf("Pray, enter your message, noble traveler: ");
    fgets(message, sizeof(message), stdin);
    
    // Remove newline character that fgets introduces
    message[strcspn(message, "\n")] = 0;

    hash_value = knighthash(message);
    
    // Etch the message and hash upon the parchment of history
    save_to_parchment("hash_log.txt", message, hash_value);

    printf("Lo! The hash of thy message is: %u\n", hash_value);
    printf("It has been inscribed upon the parchment of memory!\n");

    // Celebrate the success!
    printf("\nLet a cheer erupt from the halls as we conclude our revelry!\n");
    printf("May thy words be forever protected by the Knight's Hash!\n");

    return 0;
}