//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void haunted_house(int rooms, int ghosts) {
    srand(time(NULL));
    int ghost_rooms[ghosts];
    for (int i = 0; i < ghosts; i++) {
        ghost_rooms[i] = rand() % rooms;
    }

    int player_room = 0;
    while (1) {
        system("clear");
        printf("You are in room %d.\n", player_room);
        printf("There are %d ghosts in the house.\n", ghosts);

        int choice;
        printf("What would you like to do?\n");
        printf("1. Move to another room\n");
        printf("2. Check for ghosts\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int new_room;
                printf("Enter the room number you want to move to: ");
                scanf("%d", &new_room);
                if (new_room >= 0 && new_room < rooms) {
                    player_room = new_room;
                } else {
                    printf("Invalid room number.\n");
                }
                break;
            case 2:
                int ghost_count = 0;
                for (int i = 0; i < ghosts; i++) {
                    if (ghost_rooms[i] == player_room) {
                        printf("There is a ghost in this room!\n");
                        ghost_count++;
                    }
                }
                if (ghost_count == 0) {
                    printf("There are no ghosts in this room.\n");
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
}

int main() {
    int rooms, ghosts;
    printf("Enter the number of rooms in the house: ");
    scanf("%d", &rooms);
    printf("Enter the number of ghosts in the house: ");
    scanf("%d", &ghosts);

    haunted_house(rooms, ghosts);

    return 0;
}