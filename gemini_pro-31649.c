//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_BAGS 100
#define MAX_PLAYERS 4

// Baggage types
typedef enum {
    HAND_LUGGAGE,
    CHECKED_BAGGAGE
} baggage_type;

// Baggage struct
typedef struct {
    int id;
    baggage_type type;
    int weight;
    int destination;
} baggage;

// Player struct
typedef struct {
    int id;
    int score;
    int bags_handled;
} player;

// Shared memory
baggage bags[MAX_BAGS];
int num_bags = 0;
sem_t mutex;
sem_t empty;
sem_t full;

// Function to generate a random baggage
baggage generate_baggage() {
    baggage b;
    b.id = rand() % 1000;
    b.type = rand() % 2;
    b.weight = rand() % 20 + 1;
    b.destination = rand() % 4;
    return b;
}

// Function to add a baggage to the shared memory
void add_baggage(baggage b) {
    sem_wait(&empty);
    sem_wait(&mutex);
    bags[num_bags] = b;
    num_bags++;
    sem_post(&mutex);
    sem_post(&full);
}

// Function to get a baggage from the shared memory
baggage* get_baggage() {
    sem_wait(&full);
    sem_wait(&mutex);
    num_bags--;
    baggage* b = &bags[num_bags];
    sem_post(&mutex);
    sem_post(&empty);
    return b;
}

// Function to handle a baggage
void handle_baggage(player* p, baggage* b) {
    // Increment the player's score
    p->score += b->weight;

    // Increment the player's bags handled count
    p->bags_handled++;

    // Print the baggage information
    printf("Player %d handled baggage %d: type %d, weight %d, destination %d\n", p->id, b->id, b->type, b->weight, b->destination);
}

// Function to run the player thread
void* player_thread(void* arg) {
    player* p = (player*)arg;

    while (1) {
        // Get a baggage from the shared memory
        baggage* b = get_baggage();

        // Handle the baggage
        handle_baggage(p, b);
    }

    return NULL;
}

int main() {
    // Initialize the shared memory
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, MAX_BAGS);
    sem_init(&full, 0, 0);

    // Initialize the players
    player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].id = i;
        players[i].score = 0;
        players[i].bags_handled = 0;
    }

    // Create the player threads
    pthread_t player_threads[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&player_threads[i], NULL, player_thread, &players[i]);
    }

    // Generate baggage and add it to the shared memory
    for (int i = 0; i < MAX_BAGS; i++) {
        baggage b = generate_baggage();
        add_baggage(b);
    }

    // Join the player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(player_threads[i], NULL);
    }

    // Print the results
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d: score %d, bags handled %d\n", players[i].id, players[i].score, players[i].bags_handled);
    }

    return 0;
}