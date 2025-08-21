//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 5
#define TREASURE_ROOM 3
#define MONSTER_ROOM 4

typedef struct {
    int room_id;
    int has_treasure;
    int has_monster;
} Room;

void initialize_rooms(Room rooms[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_id = i + 1;
        rooms[i].has_treasure = (i == TREASURE_ROOM) ? 1 : 0;
        rooms[i].has_monster = (i == MONSTER_ROOM) ? 1 : 0;
    }
}

void display_intro() {
    printf("Welcome to the Dungeon Adventure!\n");
    printf("===================================\n");
    printf("You are standing at the entrance of a dark dungeon.\n");
    printf("Your goal is to find the treasure hidden in one of the rooms,\n");
    printf("but beware of the monster that lurks in one of them!\n");
    printf("Good luck!\n\n");
}

void display_room_info(Room room) {
    printf("You entered room %d.\n", room.room_id);
    if (room.has_treasure) {
        printf("You have found a treasure here!\n");
    }
    if (room.has_monster) {
        printf("A monster appears! You need to escape!\n");
    }
}

int main() {
    srand(time(NULL));
    Room rooms[MAX_ROOMS];
    initialize_rooms(rooms);
    
    display_intro();
    
    int current_room = 0;
    char choice;

    while (1) {
        display_room_info(rooms[current_room]);
        
        if (rooms[current_room].has_treasure) {
            printf("Congratulations! You won the game by finding the treasure!\n");
            break;
        }

        if (rooms[current_room].has_monster) {
            printf("Game Over! You were eaten by the monster!\n");
            break;
        }

        printf("Do you want to move to the next room? (y/n): ");
        choice = getchar();
        getchar(); // consume newline character after getchar()
        
        if (choice == 'y' || choice == 'Y') {
            if (current_room < MAX_ROOMS - 1) {
                current_room++;
            } else {
                printf("You are at the end of the dungeon. No more rooms to explore!\n");
                break;
            }
        } else {
            printf("You decided to stay in the room. Exiting the game...\n");
            break;
        }
    }

    printf("Thank you for playing!\n");
    return 0;
}