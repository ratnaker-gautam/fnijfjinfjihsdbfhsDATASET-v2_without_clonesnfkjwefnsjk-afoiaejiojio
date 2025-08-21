//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <stdbool.h>

// Function to play a move
void* play_move(void* args) {
    int *move = (int*)args;
    printf("Playing move: %d\n", *move);
    *move = 0; // Move played
    return NULL;
}

// Function to handle SIGINT (Ctrl+C) signal
void sig_handler(int sig) {
    printf("Stopping AI\n");
    pthread_exit(NULL);
}

// Function to run the AI
void run_ai(void) {
    int move;

    // Initialize move to 0
    move = 0;

    // Run the AI in a separate thread
    pthread_t thread;
    pthread_create(&thread, NULL, play_move, &move);

    // Wait for the AI to finish
    while (move!= 0) {
        usleep(100000);
    }

    // Cleanup
    pthread_exit(NULL);
}

int main(void) {
    // Install signal handler for Ctrl+C
    signal(SIGINT, sig_handler);

    // Run the AI
    run_ai();

    return 0;
}