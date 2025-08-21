//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PLAYERS 5
#define SIGNAL_LENGTH 256
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char name[20];
    float signal[SIGNAL_LENGTH];
} Player;

// Function to generate a synthetic audio signal
void generate_signal(float *signal, int length, float frequency, float sample_rate) {
    for (int i = 0; i < length; i++) {
        signal[i] = sinf(2 * M_PI * frequency * ((float)i / sample_rate));
    }
}

// Function to apply a simple echo effect to the signal
void apply_echo(float *signal, int length, float decay) {
    for (int i = 1; i < length; i++) {
        signal[i] += decay * signal[i - 1];
    }
}

// Function to print the audio signal in a readable format
void print_signal(float *signal, int length) {
    for (int i = 0; i < length; i++) {
        printf("%.2f ", signal[i]);
    }
    printf("\n");
}

// Function to display player status
void display_player_status(Player players[], int num_players) {
    printf("Current Players:\n");
    for (int i = 0; i < num_players; i++) {
        printf(" - %s\n", players[i].name);
    }
}

// Function to handle player actions
void player_action(Player *player, float frequency, float sample_rate) {
    printf("%s is generating a signal.\n", player->name);
    generate_signal(player->signal, SIGNAL_LENGTH, frequency, sample_rate);
    printf("Generated Signal for %s:\n", player->name);
    print_signal(player->signal, 10);  // Print first 10 samples
}

// Multiplayer main function
int main() {
    int num_players = 0;
    Player players[MAX_PLAYERS];
    float sample_rate = 44100.0;
    float decay = 0.5;

    while (num_players < MAX_PLAYERS) {
        printf("Enter player name (or 'exit' to finish): ");
        fgets(players[num_players].name, sizeof(players[num_players].name), stdin);
        players[num_players].name[strcspn(players[num_players].name, "\n")] = 0; // Remove newline

        if (strcmp(players[num_players].name, "exit") == 0) {
            break;
        }

        num_players++;
        display_player_status(players, num_players);
    }

    printf("\nSignal Processing Simulation\n");
    printf("------------------------------\n");

    for (int i = 0; i < num_players; i++) {
        player_action(&players[i], (float)(i + 1), sample_rate);
        apply_echo(players[i].signal, SIGNAL_LENGTH, decay);
        printf("Processed Signal with Echo for %s:\n", players[i].name);
        print_signal(players[i].signal, 10);  // Print first 10 samples
    }

    return 0;
}