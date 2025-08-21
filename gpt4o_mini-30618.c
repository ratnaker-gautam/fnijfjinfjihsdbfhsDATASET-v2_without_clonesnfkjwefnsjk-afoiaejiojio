//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

// The mighty hash function, whispered through the ages, forged in the fires of computation.
uint32_t mystical_hash(const char *input) {
    uint32_t hash = 2166136261u; // The Great Prime
    
    for (size_t i = 0; i < strlen(input); i++) {
        hash ^= (uint32_t)input[i]; // XOR'ing with character's ASCII value
        hash *= 16777619; // A magical prime multiplier
    }
    
    return hash; // Returns the enchanted hash
}

// Envelopes the mystical energies of the input and output the enchantment with style
void print_hash(const char *input) {
    uint32_t hash = mystical_hash(input);

    printf("The Original Input: \"%s\"\n", input);
    printf("The Enchanted Hash: 0x%08X\n\n", hash);
}

// Twilight forest, where strings are turned into magical creatures
void explore_strings() {
    const char *creatures[] = {
        "Knight of the Round Table",
        "Dragon of the Deep",
        "Fairy of the Mist",
        "Dwarven Warrior",
        "Elven Mage",
        "Vampire Hunter",
        "Phoenix Reborn",
        "Golem of Stone",
        "Wizard's Apprentice",
        "Treasure Hunter"
    };

    printf("In the enchanting realm of strings...\n");
    for (size_t i = 0; i < sizeof(creatures) / sizeof(creatures[0]); i++) {
        print_hash(creatures[i]);
    }
}

int main() {
    printf("Welcome to the Realm of Hashes\n");
    printf("Where strings turn into magical hashes!\n\n");

    // A grand entrance to explore our mystical creatures.
    explore_strings();

    // Interact with the user to discover personal secrets.
    char user_input[256];
    
    printf("Step into the realm! Enter a magical phrase:\n> ");
    fgets(user_input, sizeof(user_input), stdin);
    
    // Remove the newline character, if present
    user_input[strcspn(user_input, "\n")] = 0;

    // Unveil the magic hidden in the user's input.
    print_hash(user_input);

    printf("As the shadows fade, your magic shall remain...\n");
    return 0;
}