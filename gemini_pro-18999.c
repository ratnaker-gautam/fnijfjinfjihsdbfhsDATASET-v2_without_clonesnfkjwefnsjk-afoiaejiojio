//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

// Player struct
typedef struct player {
    char name[20];
    int steps;
    int calories;
    int distance;
    int rank;
} player;

// Shared data struct
typedef struct shared_data {
    player players[10];  // Array of players
    int num_players;     // Number of players
    sem_t mutex;         // Mutex for protecting shared data
} shared_data;

// Function to initialize shared data
void init_shared_data(shared_data *sd) {
    sd->num_players = 0;
    sem_init(&sd->mutex, 0, 1);
}

// Function to add a player to shared data
void add_player(shared_data *sd, player *p) {
    sem_wait(&sd->mutex);
    sd->players[sd->num_players++] = *p;
    sem_post(&sd->mutex);
}

// Function to update a player's stats
void update_player(shared_data *sd, player *p) {
    sem_wait(&sd->mutex);
    for (int i = 0; i < sd->num_players; i++) {
        if (strcmp(sd->players[i].name, p->name) == 0) {
            sd->players[i].steps = p->steps;
            sd->players[i].calories = p->calories;
            sd->players[i].distance = p->distance;
            break;
        }
    }
    sem_post(&sd->mutex);
}

// Function to get a player's rank
int get_rank(shared_data *sd, player *p) {
    sem_wait(&sd->mutex);
    int rank = 1;
    for (int i = 0; i < sd->num_players; i++) {
        if (sd->players[i].steps > p->steps) {
            rank++;
        }
    }
    sem_post(&sd->mutex);
    return rank;
}

// Function to print the leaderboard
void print_leaderboard(shared_data *sd) {
    sem_wait(&sd->mutex);
    printf("Leaderboard:\n");
    for (int i = 0; i < sd->num_players; i++) {
        printf("%s: %d steps\n", sd->players[i].name, sd->players[i].steps);
    }
    sem_post(&sd->mutex);
}

// Function to run the fitness tracker
void *run_fitness_tracker(void *arg) {
    shared_data *sd = (shared_data *)arg;

    // Get player name
    char name[20];
    printf("Enter your name: ");
    scanf("%s", name);

    // Create player
    player p;
    strcpy(p.name, name);
    p.steps = 0;
    p.calories = 0;
    p.distance = 0;

    // Add player to shared data
    add_player(sd, &p);

    // Main loop
    while (1) {
        // Get user input
        int choice;
        printf("1. Update steps\n2. Update calories\n3. Update distance\n4. Get rank\n5. Print leaderboard\n6. Quit\n");
        scanf("%d", &choice);

        // Handle user input
        switch (choice) {
            case 1:
                // Update steps
                int steps;
                printf("Enter number of steps: ");
                scanf("%d", &steps);
                p.steps += steps;
                update_player(sd, &p);
                break;
            case 2:
                // Update calories
                int calories;
                printf("Enter number of calories burned: ");
                scanf("%d", &calories);
                p.calories += calories;
                update_player(sd, &p);
                break;
            case 3:
                // Update distance
                int distance;
                printf("Enter distance traveled (in meters): ");
                scanf("%d", &distance);
                p.distance += distance;
                update_player(sd, &p);
                break;
            case 4:
                // Get rank
                int rank = get_rank(sd, &p);
                printf("Your rank is: %d\n", rank);
                break;
            case 5:
                // Print leaderboard
                print_leaderboard(sd);
                break;
            case 6:
                // Quit
                return NULL;
            default:
                printf("Invalid choice\n");
        }
    }

    return NULL;
}

int main() {
    // Initialize shared data
    shared_data sd;
    init_shared_data(&sd);

    // Create threads
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, run_fitness_tracker, &sd);
    }

    // Join threads
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}