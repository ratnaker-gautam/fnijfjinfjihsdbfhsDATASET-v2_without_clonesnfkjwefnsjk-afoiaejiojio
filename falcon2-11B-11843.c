//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: mathematical
#include <stdio.h>

int main() {
    int num_rooms = 10;
    int num_ghosts = 5;
    int num_doors = 20;
    int num_windows = 10;

    int total_ghosts = 0;
    int total_doors = 0;
    int total_windows = 0;

    for (int i = 0; i < num_rooms; i++) {
        int num_ghosts_in_room = 0;
        int num_doors_in_room = 0;
        int num_windows_in_room = 0;

        for (int j = 0; j < num_ghosts; j++) {
            int ghost_position = 0;
            int ghost_direction = 1;

            while (ghost_position <= 10) {
                if (ghost_position % 2 == 0) {
                    ghost_direction = -1;
                } else {
                    ghost_direction = 1;
                }

                if (ghost_position == 5) {
                    ghost_position = 6;
                } else {
                    ghost_position += ghost_direction;
                }

                if (ghost_position >= 10) {
                    ghost_position = 0;
                }

                num_ghosts_in_room++;
            }

            total_ghosts += num_ghosts_in_room;
        }

        for (int j = 0; j < num_doors; j++) {
            int door_position = 0;
            int door_direction = 1;

            while (door_position <= 10) {
                if (door_position % 2 == 0) {
                    door_direction = -1;
                } else {
                    door_direction = 1;
                }

                if (door_position == 5) {
                    door_position = 6;
                } else {
                    door_position += door_direction;
                }

                if (door_position >= 10) {
                    door_position = 0;
                }

                num_doors_in_room++;
            }

            total_doors += num_doors_in_room;
        }

        for (int j = 0; j < num_windows; j++) {
            int window_position = 0;
            int window_direction = 1;

            while (window_position <= 10) {
                if (window_position % 2 == 0) {
                    window_direction = -1;
                } else {
                    window_direction = 1;
                }

                if (window_position == 5) {
                    window_position = 6;
                } else {
                    window_position += window_direction;
                }

                if (window_position >= 10) {
                    window_position = 0;
                }

                num_windows_in_room++;
            }

            total_windows += num_windows_in_room;
        }

        printf("Room %d has %d ghosts, %d doors, and %d windows.\n", i+1, num_ghosts_in_room, num_doors_in_room, num_windows_in_room);
    }

    printf("Total ghosts: %d\n", total_ghosts);
    printf("Total doors: %d\n", total_doors);
    printf("Total windows: %d\n", total_windows);

    return 0;
}