//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char description[MAX_LENGTH];
    char option1[MAX_LENGTH];
    char option2[MAX_LENGTH];
} Room;

Room rooms[3];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int player_choice = 0;
int game_active = 1;

void* player_input(void* arg) {
    while (game_active) {
        printf("\nChoose an option (1 or 2): ");
        scanf("%d", &player_choice);
        if (player_choice < 1 || player_choice > 2) {
            printf("Invalid choice. Please enter 1 or 2.\n");
        }
    }
    return NULL;
}

void display_room(int room_number) {
    pthread_mutex_lock(&mutex);
    printf("\n%s\n", rooms[room_number].description);
    printf("1. %s\n", rooms[room_number].option1);
    printf("2. %s\n", rooms[room_number].option2);
    pthread_mutex_unlock(&mutex);
}

void* game_logic(void* arg) {
    int current_room = 0;
    while (game_active) {
        display_room(current_room);
        
        sleep(1); // Simulate time delay for game flow
        if (player_choice != 0) {
            switch (current_room) {
                case 0: // Forest
                    if (player_choice == 1) {
                        current_room = 1; // Move to the Cave
                    } else {
                        printf("You wander through the forest but find nothing of interest.\n");
                    }
                    break;
                case 1: // Cave
                    if (player_choice == 1) {
                        printf("You encounter a fierce dragon! You've been eaten.\n");
                        game_active = 0;        
                    } else {
                        current_room = 2; // Move to the Castle
                    }
                    break;
                case 2: // Castle
                    if (player_choice == 1) {
                        printf("You found treasure! You've won!\n");
                        game_active = 0;        
                    } else {
                        printf("You were caught by the castle guards. Game over.\n");
                        game_active = 0;        
                    }
                    break;
            }
            player_choice = 0; // Reset choice
        }
    }
    return NULL;
}

int main() {
    pthread_t input_thread, logic_thread;

    strcpy(rooms[0].description, "You are in a dark forest. You can go deeper or return.");
    strcpy(rooms[0].option1, "Enter the cave");
    strcpy(rooms[0].option2, "Explore the forest");

    strcpy(rooms[1].description, "You are in a scary cave. A dragon lurks nearby.");
    strcpy(rooms[1].option1, "Fight the dragon");
    strcpy(rooms[1].option2, "Flee to the castle");

    strcpy(rooms[2].description, "You are in a grand castle full of treasures.");
    strcpy(rooms[2].option1, "Claim the treasure");
    strcpy(rooms[2].option2, "Search for a way out");

    pthread_create(&input_thread, NULL, player_input, NULL);
    pthread_create(&logic_thread, NULL, game_logic, NULL);

    pthread_join(logic_thread, NULL);
    game_active = 0; // End the input thread
    pthread_join(input_thread, NULL);

    printf("Thanks for playing!\n");
    return 0;
}