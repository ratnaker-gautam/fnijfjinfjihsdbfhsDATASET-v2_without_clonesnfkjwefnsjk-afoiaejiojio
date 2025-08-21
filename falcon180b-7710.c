//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RAND_MAX 1000 // Maximum value for random number generation

// Function to generate random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to display haunted house rooms
void display_room(int room_num) {
    printf("You are in room %d.\n", room_num);
}

// Function to move to next room
int move_to_next_room(int curr_room) {
    int next_room = rand_num(1, 10); // Generate random room number between 1 and 10
    printf("You move to room %d.\n", next_room);
    return next_room;
}

// Function to check if room is haunted
int is_haunted(int room_num) {
    if (room_num == 7) { // Room 7 is haunted
        printf("This room is haunted! Run!\n");
        return 1;
    }
    else {
        printf("This room is safe.\n");
        return 0;
    }
}

// Main function
int main() {
    int curr_room = 1; // Start in room 1
    srand(time(NULL)); // Seed random number generator with current time
    
    while (1) {
        display_room(curr_room);
        if (is_haunted(curr_room)) { // Check if current room is haunted
            printf("You are too scared to continue.\n");
            break;
        }
        curr_room = move_to_next_room(curr_room); // Move to next room
    }
    
    return 0;
}