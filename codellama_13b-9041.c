//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: expert-level
/*
 * Tower of Hanoi problem
 *
 * A program to solve the Tower of Hanoi problem using the expert-level style
 *
 * Compile with:
 * $ gcc -o hanoi hanoi.c
 *
 * Run with:
 * $ ./hanoi
 */

#include <stdio.h>
#include <stdlib.h>

#define NUM_DISKS 5

// Function prototypes
void print_instructions();
void play_game();
void move_disk(int disk_size, char from_rod, char to_rod);

// Main function
int main() {
    print_instructions();
    play_game();
    return 0;
}

// Print instructions
void print_instructions() {
    printf("Welcome to the Tower of Hanoi game!\n");
    printf("You will be presented with a set of disks, each with a unique size.\n");
    printf("Your goal is to move all the disks from the left rod to the right rod.\n");
    printf("You can only move one disk at a time, and you can only move a disk from the top of a rod to the top of another rod.\n");
    printf("The game will start with %d disks, and you will be given the option to move each disk individually.\n", NUM_DISKS);
    printf("Good luck!\n\n");
}

// Play game
void play_game() {
    int i;
    for (i = NUM_DISKS; i >= 1; i--) {
        move_disk(i, 'A', 'C');
    }
}

// Move disk
void move_disk(int disk_size, char from_rod, char to_rod) {
    printf("Moving disk %d from rod %c to rod %c\n", disk_size, from_rod, to_rod);
}