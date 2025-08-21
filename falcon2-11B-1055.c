//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

void print_room(int room_number) {
    switch (room_number) {
        case 1:
            printf("You are in the living room.\n");
            break;
        case 2:
            printf("You are in the kitchen.\n");
            break;
        case 3:
            printf("You are in the dining room.\n");
            break;
        case 4:
            printf("You are in the hallway.\n");
            break;
        case 5:
            printf("You are in the bedroom.\n");
            break;
        case 6:
            printf("You are in the bathroom.\n");
            break;
        default:
            printf("You are in a spooky room.\n");
    }
}

void move_room(int current_room, int direction) {
    switch (direction) {
        case 1:
            if (current_room!= 5) {
                printf("You moved to the living room.\n");
                current_room = 1;
            }
            break;
        case 2:
            if (current_room!= 3) {
                printf("You moved to the kitchen.\n");
                current_room = 2;
            }
            break;
        case 3:
            if (current_room!= 4) {
                printf("You moved to the dining room.\n");
                current_room = 3;
            }
            break;
        case 4:
            if (current_room!= 6) {
                printf("You moved to the hallway.\n");
                current_room = 4;
            }
            break;
        case 5:
            if (current_room!= 1) {
                printf("You moved to the bedroom.\n");
                current_room = 5;
            }
            break;
        case 6:
            if (current_room!= 2) {
                printf("You moved to the bathroom.\n");
                current_room = 6;
            }
            break;
        default:
            printf("You cannot go that way.\n");
    }
}

int main() {
    int current_room = 1;

    while (current_room!= 7) {
        printf("You are in room %d.\n", current_room);
        print_room(current_room);

        printf("What direction do you want to move? 1 for left, 2 for right, 3 for forward, 4 for back, 5 for up, 6 for down.\n");
        int direction = getchar();

        move_room(current_room, direction);
    }

    return 0;
}