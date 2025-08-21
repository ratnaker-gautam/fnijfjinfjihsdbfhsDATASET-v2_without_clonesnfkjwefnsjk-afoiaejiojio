//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 10 // number of disks
#define D 3 // number of pegs
#define MAX_TRIES 1000 // maximum number of tries

// function to print the current state of the pegs
void print_state(int peg, int n) {
    for (int i = 0; i < n; i++) {
        if (i == peg)
            printf("* ");
        else
            printf("- ");
    }
    printf("\n");
}

// function to check if a move is legal
int is_legal_move(int from, int to, int n) {
    if (from < 0 || from >= n || to < 0 || to >= n || to == from)
        return 0;
    return 1;
}

// function to check if the game is won
int is_game_won(int n, int to) {
    return to == (D - 1);
}

// function to generate a random move
int generate_move(int n, int from) {
    int to = rand() % n;
    while (!is_legal_move(from, to, n)) {
        to = rand() % n;
    }
    return to;
}

// function to play the game
int play_game(int n, int from, int to, int tries) {
    if (is_game_won(n, to)) {
        printf("Congratulations! You won in %d tries.\n", tries);
        return 1;
    }
    if (tries == MAX_TRIES) {
        printf("Game over. You lose.\n");
        return 0;
    }
    int move = generate_move(n, from);
    if (move == to) {
        printf("Nice move! Keep it up.\n");
    } else {
        printf("Illegal move. Try again.\n");
    }
    return play_game(n, move, to, tries + 1);
}

// main function
int main() {
    srand(time(NULL));
    int n = N;
    int from = 0;
    int to = (D - 1);
    int tries = 0;
    play_game(n, from, to, tries);
    return 0;
}