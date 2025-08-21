//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to shuffle the cards
void shuffle(int deck[52]) {
    for (int i = 0; i < 52; i++) {
        int j = rand() % 52;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to print the cards
void print_deck(int deck[52]) {
    for (int i = 0; i < 52; i++) {
        printf("%s of %d\n", deck[i], i);
    }
}

// Function to check if two cards match
int match(int deck[52], int card1, int card2) {
    return (deck[card1] == deck[card2]);
}

// Function to check if the game is won
int win_game(int deck[52]) {
    int matches = 0;
    for (int i = 0; i < 52; i++) {
        for (int j = i + 1; j < 52; j++) {
            if (match(deck, i, j)) {
                matches++;
                break;
            }
        }
    }
    return matches == 13;
}

// Main function
int main() {
    int deck[52];
    
    // Initialize the deck
    for (int i = 0; i < 52; i++) {
        deck[i] = i;
    }
    
    // Shuffle the deck
    shuffle(deck);
    
    // Print the deck
    printf("Initial Deck:\n");
    print_deck(deck);
    printf("\n");
    
    // Play the game
    int turns = 1;
    int face_up[2];
    int face_down[2];
    int card1, card2;
    
    // Loop until the game is won or lost
    while (!win_game(deck)) {
        printf("Turn %d:\n", turns);
        print_deck(deck);
        
        // Flip the top card face up
        card1 = deck[0];
        deck[0] = deck[51];
        deck[51] = card1;
        
        // Flip the second card face down
        card2 = deck[1];
        deck[1] = deck[50];
        deck[50] = card2;
        
        // Print the face-up cards
        printf("Face-up cards: %d %d\n", card1, card2);
        
        // Check if the cards match
        if (match(deck, card1, card2)) {
            printf("Match!\n");
            
            // Remove the matching cards from the deck
            int temp = deck[card1];
            deck[card1] = deck[card2];
            deck[card2] = temp;
            deck[card1] = deck[card2] = -1;
            
            turns++;
        }
        else {
            printf("No match. Discard the second card.\n");
            deck[card2] = -1;
        }
        
        // Print the deck
        printf("Deck after turn %d:\n", turns);
        print_deck(deck);
        printf("\n");
    }
    
    // Print the final result
    if (win_game(deck)) {
        printf("Congratulations! You won the game.\n");
    }
    else {
        printf("Sorry, you lost the game.\n");
    }
    
    return 0;
}