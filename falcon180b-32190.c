//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_GENOME_LENGTH 1000

//Structure to hold player information
typedef struct {
    char name[20];
    int score;
    char genome[MAX_GENOME_LENGTH];
} Player;

//Function to initialize a player's genome with random nucleotides
void init_genome(Player *player) {
    for (int i = 0; i < MAX_GENOME_LENGTH; i++) {
        player->genome[i] = (rand() % 4) + 'A';
    }
    player->genome[MAX_GENOME_LENGTH - 1] = '\0';
}

//Function to print a player's genome
void print_genome(Player player) {
    printf("Player %s's genome: %s\n", player.name, player.genome);
}

//Function to compare two genomes and return a similarity score
int compare_genomes(char *genome1, char *genome2) {
    int score = 0;
    for (int i = 0; i < strlen(genome1); i++) {
        if (genome1[i] == genome2[i]) {
            score++;
        }
    }
    return score;
}

//Main function for the game
int main() {
    srand(time(NULL));

    //Initialize players
    Player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        init_genome(&players[i]);
    }

    //Simulate genome sequencing
    for (int i = 0; i < MAX_PLAYERS - 1; i++) {
        for (int j = i + 1; j < MAX_PLAYERS; j++) {
            int score = compare_genomes(players[i].genome, players[j].genome);
            printf("The similarity score between Player %s and Player %s is %d.\n", players[i].name, players[j].name, score);
        }
    }

    return 0;
}