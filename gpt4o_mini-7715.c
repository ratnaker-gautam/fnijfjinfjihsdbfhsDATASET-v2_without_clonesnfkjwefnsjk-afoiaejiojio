//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_KNIGHTS 5
#define NUM_DRAGONS 3
#define MAX_ADVENTURES 3

typedef struct {
    int knight_id;
    int adventures;
} Knight;

typedef struct {
    int dragon_id;
} Dragon;

// Function prototypes
void* knight_adventure(void* arg);
void* dragon_guard(void* arg);
void encounter(Knight* knight, Dragon* dragon);

// The main court where our brave knights and ferocious dragons meet
int main(void) {
    pthread_t knights[NUM_KNIGHTS];
    pthread_t dragons[NUM_DRAGONS];
    
    Knight knight_data[NUM_KNIGHTS];
    Dragon dragon_data[NUM_DRAGONS];

    // Initialize the knights and dragons
    for (int i = 0; i < NUM_KNIGHTS; i++) {
        knight_data[i].knight_id = i + 1;
        knight_data[i].adventures = 0;
        pthread_create(&knights[i], NULL, knight_adventure, (void*)&knight_data[i]);
    }

    for (int j = 0; j < NUM_DRAGONS; j++) {
        dragon_data[j].dragon_id = j + 1;
        pthread_create(&dragons[j], NULL, dragon_guard, (void*)&dragon_data[j]);
    }

    // Wait for all knights to finish their quests
    for (int i = 0; i < NUM_KNIGHTS; i++) {
        pthread_join(knights[i], NULL);
    }

    // Let the dragons finish their guards before the program ends
    for (int j = 0; j < NUM_DRAGONS; j++) {
        pthread_join(dragons[j], NULL);
    }

    printf("\nThe battle of knights and dragons has concluded!\n");

    return 0;
}

// The noble knights embark on their dangerous quests
void* knight_adventure(void* arg) {
    Knight* knight = (Knight*)arg;

    while (knight->adventures < MAX_ADVENTURES) {
        printf("Knight %d is setting forth on an adventure!\n", knight->knight_id);
        sleep(rand() % 3 + 1);  // Knights take time to complete their quests
        printf("Knight %d has completed an adventure!\n", knight->knight_id);
        knight->adventures++;

        // Every time a knight returns, he may face a dragon
        Dragon dragon = { .dragon_id = rand() % NUM_DRAGONS + 1 };
        encounter(knight, &dragon);
    }

    pthread_exit(NULL);
}

// The vigilant dragons guard the kingdom
void* dragon_guard(void* arg) {
    Dragon* dragon = (Dragon*)arg;

    while (1) {
        sleep(rand() % 5 + 2);  // Dragons patrol the land randomly
        
        printf("Dragon %d is watching over the kingdom.\n", dragon->dragon_id);
        // Dragons may be called upon to confront returning knights
    }

    pthread_exit(NULL);
}

// The encounter between a knight and a dragon
void encounter(Knight* knight, Dragon* dragon) {
    printf("Knight %d has come face to face with Dragon %d!\n", knight->knight_id, dragon->dragon_id);
    
    if (rand() % 2) {  // Random outcome of the encounter
        printf("Knight %d bravely vanquished Dragon %d!\n", knight->knight_id, dragon->dragon_id);
    } else {
        printf("Knight %d was bested by Dragon %d. He must flee!\n", knight->knight_id, dragon->dragon_id);
    }
    printf("Knight %d returns to the castle after the encounter.\n\n", knight->knight_id);
}