//GPT-4o-mini DATASET v1.0 Category: Tower of Hanoi Problem ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_DISCS 10
#define NUM_PEGS 3

typedef struct {
    int numDiscs;
    char source;
    char target;
    char auxiliary;
    int delay;
} TowerOfHanoi;

// Function to simulate moving a disc
void moveDisc(char from, char to, int disc) {
    printf("Move disc %d from peg %c to peg %c\n", disc, from, to);
    fflush(stdout);
    usleep(1000000); // Delay to simulate time taken for moving a disc
}

// Recursive function to solve Tower of Hanoi
void *solveTowerOfHanoi(void *arg) {
    TowerOfHanoi *hanoi = (TowerOfHanoi *)arg;
    
    if (hanoi->numDiscs == 1) {
        moveDisc(hanoi->source, hanoi->target, 1);
        return NULL;
    }

    TowerOfHanoi smallerProblem1 = {hanoi->numDiscs - 1, hanoi->source, hanoi->auxiliary, hanoi->target, hanoi->delay};
    TowerOfHanoi smallerProblem2 = {1, hanoi->source, hanoi->target, hanoi->auxiliary, hanoi->delay};
    TowerOfHanoi smallerProblem3 = {hanoi->numDiscs - 1, hanoi->auxiliary, hanoi->target, hanoi->source, hanoi->delay};

    // Create threads to handle the three parts
    pthread_t threads[3];

    pthread_create(&threads[0], NULL, solveTowerOfHanoi, (void *)&smallerProblem1);
    pthread_join(threads[0], NULL);
    
    pthread_create(&threads[1], NULL, solveTowerOfHanoi, (void *)&smallerProblem2);
    pthread_join(threads[1], NULL);
    
    pthread_create(&threads[2], NULL, solveTowerOfHanoi, (void *)&smallerProblem3);
    pthread_join(threads[2], NULL);

    return NULL;
}

int main(int argc, char *argv[]) {
    int numDiscs;
    
    // Handling user input for number of discs
    if (argc != 2) {
        printf("Usage: %s <number_of_discs (1-%d)>\n", argv[0], MAX_DISCS);
        return 1;
    }

    numDiscs = atoi(argv[1]);

    if (numDiscs < 1 || numDiscs > MAX_DISCS) {
        printf("Please enter a number of discs between 1 and %d.\n", MAX_DISCS);
        return 1;
    }

    TowerOfHanoi hanoi = {numDiscs, 'A', 'C', 'B', 1};

    // Create a thread to start solving the Tower of Hanoi
    pthread_t mainThread;
    pthread_create(&mainThread, NULL, solveTowerOfHanoi, (void *)&hanoi);
    
    // Wait for the main thread to finish
    pthread_join(mainThread, NULL);
    
    printf("Completed moving %d discs from peg A to peg C!\n", numDiscs);
    
    return 0;
}