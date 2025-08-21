//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print a spooky message
void spooky_message(int room_number) {
    if (room_number == 1) {
        printf("The door creaks open, revealing a dimly lit hallway.\n");
        printf("The air is thick with dust and the scent of decay.\n");
        printf("As you take a step forward, the floorboards groan beneath your feet.\n");
    } else if (room_number == 2) {
        printf("You find yourself in a large room filled with cobwebs.\n");
        printf("A single candle flickers on a dusty table in the center of the room.\n");
        printf("As you approach the table, you notice an old diary lying open next to the candle.\n");
    } else if (room_number == 3) {
        printf("The room is freezing cold, and your breath fogs up in front of you.\n");
        printf("In the corner of the room, you see a ghostly figure hovering just above the ground.\n");
        printf("As it turns to face you, its eyes glow an eerie shade of blue.\n");
    } else if (room_number == 4) {
        printf("You enter a room filled with antique furniture covered in sheets.\n");
        printf("As you walk past a large mirror, you catch a glimpse of a shadowy figure standing behind you.\n");
        printf("When you turn around, there's no one there.\n");
    } else if (room_number == 5) {
        printf("The room is completely dark, and you can't see anything.\n");
        printf("Suddenly, a pair of glowing red eyes appears in front of you.\n");
        printf("A deep, menacing voice whispers in your ear, 'Get out.'\n");
    }
}

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to simulate moving through the haunted house
void move(int current_room) {
    int next_room;

    // Randomly choose the next room
    next_room = rand_int(1, 5);

    // Check if the next room is the exit
    if (next_room == 5) {
        printf("You've made it out of the haunted house!\n");
        exit(0);
    }

    // Print a spooky message for the current room
    spooky_message(current_room);

    // Move to the next room
    current_room = next_room;
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Start in room 1
    int current_room = 1;

    // Loop until the player escapes the haunted house
    while (current_room!= 5) {
        move(current_room);
    }

    return 0;
}