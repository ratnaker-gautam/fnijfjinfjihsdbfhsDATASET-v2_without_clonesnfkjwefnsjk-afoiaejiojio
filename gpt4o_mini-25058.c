//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 20

typedef struct {
    char name[20];
    int tokens;
    int obstacles;
} Character;

void achieveLoveTokens(Character *character, int *tokensAvailable, int numTokens) {
    int i, totalTokens = 0;
    
    for (i = 0; i < numTokens; i++) {
        // Take the token if no obstacle is present
        if (tokensAvailable[i] > 0) {
            totalTokens += tokensAvailable[i];
            tokensAvailable[i] = 0; // Remove the token after collecting
            printf("%s collects a love token! Total tokens: %d\n", character->name, totalTokens);
        } else {
            printf("%s encounters an obstacle and cannot collect token at position %d.\n", character->name, i);
        }
    }
    
    character->tokens = totalTokens;
}

void displayCharacterStatus(Character *character) {
    printf("Character: %s\n", character->name);
    printf("Tokens: %d\n", character->tokens);
    printf("Obstacles encountered: %d\n", character->obstacles);
}

int main() {
    Character romeo = {"Romeo", 0, 0};
    Character juliet = {"Juliet", 0, 0};
    
    int tokensAvailable[MAX_TOKENS];
    int obstacles[MAX_TOKENS];
    
    // Initialize tokens available (1 means available, 0 means an obstacle)
    for (int i = 0; i < MAX_TOKENS; i++) {
        if (rand() % 2) { // Randomly assign tokens or obstacles
            tokensAvailable[i] = rand() % 3 + 1; // 1 to 3 tokens
            obstacles[i] = 0;
        } else {
            tokensAvailable[i] = 0;
            obstacles[i] = 1; // An obstacle is present
            romeo.obstacles++; // Count obstacle for Romeo
            juliet.obstacles++; // Count obstacle for Juliet
        }
    }
    
    printf("Tokens available (each number represents tokens at that position):\n");
    for (int i = 0; i < MAX_TOKENS; i++) {
        printf("%d ", tokensAvailable[i]);
    }
    printf("\n\n");
    
    // Romeo and Juliet gather love tokens
    achieveLoveTokens(&romeo, tokensAvailable, MAX_TOKENS);
    achieveLoveTokens(&juliet, tokensAvailable, MAX_TOKENS);
    
    // Display their status
    printf("\nFinal Status:\n");
    displayCharacterStatus(&romeo);
    displayCharacterStatus(&juliet);
    
    if (romeo.tokens > juliet.tokens) {
        printf("Romeo wins in gathering love tokens!\n");
    } else if (juliet.tokens > romeo.tokens) {
        printf("Juliet wins in gathering love tokens!\n");
    } else {
        printf("It's a tie! Love is equal!\n");
    }
    
    return 0;
}