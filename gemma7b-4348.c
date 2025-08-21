//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: intelligent
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

void play_haunted_house(int difficulty) {
    int room_num, item_num, choice, haunted_flag = 0;
    char item_name[20];

    // Create a haunted house map
    int map[5][5] = {
        {0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 1, 0},
        {0, 0, 0, 0, 1}
    };

    // Place items in the house
    map[1][1] = 2;
    map[2][2] = 3;
    map[3][2] = 4;
    map[4][1] = 5;

    // Set the difficulty of the haunted house
    switch (difficulty) {
        case 1:
            haunted_flag = 1;
            break;
        case 2:
            haunted_flag = 2;
            break;
        case 3:
            haunted_flag = 3;
            break;
    }

    // Start the game
    while (!haunted_flag) {
        // Display the room layout
        printf("You are in Room %d. There are three doors: North, South, East, West.\n", room_num);

        // Get the player's choice
        printf("Enter your choice (N/S/E/W): ");
        scanf("%c", &choice);

        // Move to the next room
        switch (choice) {
            case 'N':
                room_num++;
                break;
            case 'S':
                room_num--;
                break;
            case 'E':
                room_num++;
                break;
            case 'W':
                room_num--;
                break;
        }

        // Check if the room is haunted
        if (map[room_num][room_num] == 1) {
            haunted_flag = 1;
            printf("You have entered a haunted room! Prepare for a fright...\n");
        }
    }

    // Game over
    printf("You have escaped the haunted house!\n");
}

int main() {
    play_haunted_house(2);

    return 0;
}