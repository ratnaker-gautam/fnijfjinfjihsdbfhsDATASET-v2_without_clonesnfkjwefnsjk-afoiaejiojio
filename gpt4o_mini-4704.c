//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: medieval
#include <stdio.h>
#include <string.h>

// A merry tale of the hash knights and the quest for integrity
#define HASH_LENGTH 16

// Function prototypes for our ancient hash crafting
void prepare_message(const char *message, char *prepared);
void create_hash(const char *prepared, char hash[HASH_LENGTH]);
void display_hash(const char hash[HASH_LENGTH]);

int main() {
    char message[256];
    char prepared[256];
    char hash[HASH_LENGTH];

    // A brave knight approaches the sage
    printf("Hark! Speak thy secret message unto the hash smith:\n");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline character

    // The sage prepares the message for hashing
    prepare_message(message, prepared);

    // The sacred hash is forged in the fires of computation
    create_hash(prepared, hash);

    // The knight displays the mighty hash
    display_hash(hash);

    return 0;
}

// Prepare the message for the hashing ritual
void prepare_message(const char *message, char *prepared) {
    // For this tale, we shall simply copy the message and apply a small transformation
    int length = strlen(message);
    for (int i = 0; i < length; i++) {
        prepared[i] = message[i] + 3; // Shift characters by 3, like a secret scroll
    }
    prepared[length] = '\0'; // Null-terminate the string
}

// Create the hash from the prepared message
void create_hash(const char *prepared, char hash[HASH_LENGTH]) {
    unsigned long hash_value = 5381; // A value sung of in ancient bard tales
    int c;

    // Process each character of the prepared message
    while ((c = *prepared++)) {
        hash_value = ((hash_value << 5) + hash_value) + c; // d * 33 + c
    }

    // Convert hash_value to hexadecimal string representation
    for (int i = 0; i < HASH_LENGTH; i++) {
        hash[i] = "0123456789abcdef"[hash_value % 16]; // Map to hex
        hash_value /= 16; // Prepare for the next character
    }
}

// Display the hash to the audience assembled
void display_hash(const char hash[HASH_LENGTH]) {
    printf("Behold the sacred hash of thy message:\n");
    for (int i = 0; i < HASH_LENGTH; i++) {
        printf("%c", hash[i]); // Print each character of the hash
    }
    printf("\n"); // Conclude with a flourish
}