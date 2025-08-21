//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define NUM_PLAYERS 5
#define MAX_CONSPIRACIES 10
#define MAX_TITLE_LENGTH 50
#define MAX_DETAIL_LENGTH 200

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char detail[MAX_DETAIL_LENGTH];
} ConspiracyTheory;

ConspiracyTheory theories[MAX_CONSPIRACIES];
int current_theory_index = 0;
pthread_mutex_t mutex;

void initialize_theories() {
    strcpy(theories[0].title, "The Moon is a Hologram");
    strcpy(theories[0].detail, "The Moon does not exist. It's a hologram created by the elite to control our perception of reality.");

    strcpy(theories[1].title, "Birds are Government Drones");
    strcpy(theories[1].detail, "All birds are surveillance drones created by the government to spy on citizens.");

    strcpy(theories[2].title, "The Earth is Flat and Hollow");
    strcpy(theories[2].detail, "Not only is the Earth flat, but it is also hollow, containing a paradise of hidden creatures inside!");

    strcpy(theories[3].title, "Aliens are Time Travelers");
    strcpy(theories[3].detail, "Aliens are actually our descendants, traveling back in time to study their origins and avoid extinction.");

    strcpy(theories[4].title, "Bigfoot is an Interdimensional Being");
    strcpy(theories[4].detail, "Bigfoot is not just a myth; he is an interdimensional being using portals to avoid being caught.");

    strcpy(theories[5].title, "The Internet is Controlled by Lizard People");
    strcpy(theories[5].detail, "All data flowing through the internet is monitored by an elite group of lizard people living under the surface of the Earth.");

    strcpy(theories[6].title, "Time is an Illusion Created by Cats");
    strcpy(theories[6].detail, "Cats have invented time to keep humans in their servitude, making life revolve around their schedule.");

    strcpy(theories[7].title, "Fruits are Alien Technology");
    strcpy(theories[7].detail, "Every fruit we eat is secretly designed by aliens to keep humans under surveillance through its consumption.");

    strcpy(theories[8].title, "Weather Control by Coffee Companies");
    strcpy(theories[8].detail, "Coffee companies manipulate the weather with machines to increase coffee sales during rainy days.");

    strcpy(theories[9].title, "Historical Figures are Reborn Sims");
    strcpy(theories[9].detail, "Historical figures like Napoleon and Cleopatra were once part of a simulation that has rebooted throughout time.");
}

void* player_thread(void* arg) {
    int player_id = *(int*)arg;

    pthread_mutex_lock(&mutex);
    int theory_index = current_theory_index++;
    pthread_mutex_unlock(&mutex);

    if (theory_index >= MAX_CONSPIRACIES) {
        printf("Player %d: All conspiracy theories have been revealed!\n", player_id);
        return NULL;
    }

    printf("Player %d has revealed a conspiracy theory!\n", player_id);
    printf("Title: %s\n", theories[theory_index].title);
    printf("Details: %s\n", theories[theory_index].detail);
    printf("Player %d is thinking of how to use this theory in the game...\n\n", player_id);
    
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&mutex, NULL);
    initialize_theories();
    
    pthread_t players[NUM_PLAYERS];
    int player_ids[NUM_PLAYERS];

    for (int i = 0; i < NUM_PLAYERS; i++) {
        player_ids[i] = i + 1;
        pthread_create(&players[i], NULL, player_thread, &player_ids[i]);
    }

    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}