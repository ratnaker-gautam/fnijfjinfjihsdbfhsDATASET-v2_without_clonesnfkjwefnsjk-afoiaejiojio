//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>

#define NUM_PLAYERS 5
#define BINGO_NUM_COUNT 5
#define TOTAL_NUMBERS 75

// Bingo card structure
typedef struct {
    int numbers[BINGO_NUM_COUNT];
    bool hasBingo;
} BingoCard;

// Player structure
typedef struct {
    int id;
    BingoCard card;
} Player;

// Function to generate unique random numbers for bingo card
void generateBingoCard(BingoCard *card) {
    int count = 0;
    while (count < BINGO_NUM_COUNT) {
        int num = rand() % TOTAL_NUMBERS + 1;
        bool unique = true;

        for (int i = 0; i < count; i++) {
            if (card->numbers[i] == num) {
                unique = false;
                break;
            }
        }

        if (unique) {
            card->numbers[count++] = num;
        }
    }
    card->hasBingo = false;
}

// Function for players to draw numbers
void* playerDraw(void* arg) {
    Player *player = (Player*) arg;
    printf("Player %d draws numbers: ", player->id);

    for (int i = 0; i < BINGO_NUM_COUNT; i++) {
        int drawnNumber = rand() % TOTAL_NUMBERS + 1;
        printf("%d ", drawnNumber);
        
        // Check for Bingo (simple logic just for example)
        for (int j = 0; j < BINGO_NUM_COUNT; j++) {
            if (player->card.numbers[j] == drawnNumber) {
                player->card.hasBingo = true;
                break;
            }
        }

        if (player->card.hasBingo) {
            printf("\nPlayer %d has Bingo! Winning number: %d\n", player->id, drawnNumber);
            return NULL;
        }
    }
    printf("\nPlayer %d did not get Bingo.\n", player->id);
    return NULL;
}

int main() {
    srand(time(NULL));
    
    pthread_t threads[NUM_PLAYERS];
    Player players[NUM_PLAYERS];
    
    // Create players and generate their bingo cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].id = i + 1;
        generateBingoCard(&players[i].card);
        printf("Player %d's Bingo Card: ", players[i].id);
        for (int j = 0; j < BINGO_NUM_COUNT; j++) {
            printf("%d ", players[i].card.numbers[j]);
        }
        printf("\n");
    }
    
    // Start threads for each player
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, playerDraw, (void*) &players[i]);
    }
    
    // Wait for all threads to finish
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Game ended!\n");
    return 0;
}