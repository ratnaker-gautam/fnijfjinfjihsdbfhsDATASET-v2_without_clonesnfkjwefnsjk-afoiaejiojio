//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_SCENARIOS 5
#define ROOM_NAME_LENGTH 20

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char scenario[MAX_SCENARIOS][100];
    int scenario_count;
} Room;

Room haunted_house[MAX_ROOMS];
int player_health = 100;

void initialize_rooms() {
    strcpy(haunted_house[0].name, "Living Room");
    for (int i = 0; i < 3; i++) {
        sprintf(haunted_house[0].scenario[i], "A ghost scares you! You lose 10 health.");
    }
    haunted_house[0].scenario_count = 3;

    strcpy(haunted_house[1].name, "Kitchen");
    for (int i = 0; i < 3; i++) {
        sprintf(haunted_house[1].scenario[i], "You find a bloody knife! Lose 15 health.");
    }
    haunted_house[1].scenario_count = 3;

    strcpy(haunted_house[2].name, "Basement");
    for (int i = 0; i < 3; i++) {
        sprintf(haunted_house[2].scenario[i], "A spider bites you! Lose 5 health.");
    }
    haunted_house[2].scenario_count = 3;

    strcpy(haunted_house[3].name, "Attic");
    for (int i = 0; i < 3; i++) {
        sprintf(haunted_house[3].scenario[i], "You hear whispers! Lose 8 health.");
    }
    haunted_house[3].scenario_count = 3;

    strcpy(haunted_house[4].name, "Hallway");
    for (int i = 0; i < 3; i++) {
        sprintf(haunted_house[4].scenario[i], "A door creaks open! Lose 12 health.");
    }
    haunted_house[4].scenario_count = 3;

    // Initialize additional rooms if needed...
}

void display_status() {
    printf("Current Health: %d\n", player_health);
}

void encounter(int room_index) {
    int random_event = rand() % haunted_house[room_index].scenario_count;
    printf("You entered the %s.\n", haunted_house[room_index].name);
    printf("%s\n", haunted_house[room_index].scenario[random_event]);
    
    // Deduct health based on the scenario
    if (strstr(haunted_house[room_index].scenario[random_event], "lose")) {
        if (room_index == 0) player_health -= 10;
        else if (room_index == 1) player_health -= 15;
        else if (room_index == 2) player_health -= 5;
        else if (room_index == 3) player_health -= 8;
        else if (room_index == 4) player_health -= 12;
    }

    if (player_health <= 0) {
        printf("You succumbed to the horrors of the haunted house!\n");
        exit(0);
    }
    
    // Update player status
    display_status();
}

void enter_room() {
    int room_index;
    printf("Choose a room to enter (0-4): ");
    scanf("%d", &room_index);
    
    if (room_index < 0 || room_index >= MAX_ROOMS) {
        printf("Invalid room choice. Try again.\n");
    } else {
        encounter(room_index);
    }
}

int main() {
    srand(time(NULL));
    initialize_rooms();
    
    printf("Welcome to the Haunted House Simulator!\n");
    display_status();

    while (player_health > 0) {
        enter_room();
    }

    printf("Game over. Thank you for playing!\n");
    return 0;
}