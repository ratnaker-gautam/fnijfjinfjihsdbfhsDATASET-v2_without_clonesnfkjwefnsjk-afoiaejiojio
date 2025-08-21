//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_ROOM 10
#define NAME_SIZE 20
#define DESC_SIZE 256

typedef struct {
    char name[NAME_SIZE];
    char description[DESC_SIZE];
    int visited;
} Room;

void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].name, "Neon Alley");
    strcpy(rooms[0].description, "A dark alley shimmering with neon lights, drones hover ominously above.");
    strcpy(rooms[1].name, "Cybernetic Lab");
    strcpy(rooms[1].description, "An eerie lab filled with android parts and flickering monitors.");
    strcpy(rooms[2].name, "Hacker's Den");
    strcpy(rooms[2].description, "A small room cluttered with screens, the air crackles with electricity.");
    strcpy(rooms[3].name, "Abandoned Subway");
    strcpy(rooms[3].description, "An old subway station, the walls graffiti-laden, echoes of the past in the dark.");
    strcpy(rooms[4].name, "Data Graveyard");
    strcpy(rooms[4].description, "Mountains of discarded servers and hard drives; whispers of lost data haunt the air.");
    strcpy(rooms[5].name, "Virtual Reality Chamber");
    strcpy(rooms[5].description, "A mystical chamber where reality bends, and digital ghosts roam free.");
    strcpy(rooms[6].name, "Dark Cyber Cafe");
    strcpy(rooms[6].description, "A cafe filled with the scent of burnt coffee and secrets; shadows linger at every corner.");
    strcpy(rooms[7].name, "Rooftop Garden");
    strcpy(rooms[7].description, "A garden perched atop a skyscraper, filled with exotic plants; the city sprawls beneath.");
    strcpy(rooms[8].name, "Underground Fight Club");
    strcpy(rooms[8].description, "A smoky pit where shadows clash, the sound of flesh and metal echoes.");
    strcpy(rooms[9].name, "The Abysmal Void");
    strcpy(rooms[9].description, "A deep chasm in the city; an unsettling site surrounded by bizarre urban legends.");
}

void display_room(Room room) {
    printf("\n--- %s ---\n", room.name);
    printf("%s\n", room.description);
}

int get_random_event() {
    return rand() % 5; // 0 to 4
}

void pause_for_effect() {
    printf("\nPress Enter to continue...\n");
    getchar();
    printf("\n");
}

void encounter_event(int event) {
    switch (event) {
        case 0:
            printf("Suddenly, a holographic ghost flickers before you, reaching for your memories...\n");
            break;
        case 1:
            printf("The lights go out! You hear mechanical whirrs approaching...\n");
            break;
        case 2:
            printf("A flickering screen shows your face, but distorted and sinister...\n");
            break;
        case 3:
            printf("An echoing voice whispers secrets of the city, pulling you towards darkness...\n");
            break;
        case 4:
            printf("The ground trembles and a cybernetic beast emerges; fight or flee!\n");
            break;
        default:
            break;
    }
}

int main() {
    Room rooms[MAX_ROOM];
    initialize_rooms(rooms);

    srand(time(NULL));

    char input[10];
    int current_room_index = 0;

    while (1) {
        if (!rooms[current_room_index].visited) {
            display_room(rooms[current_room_index]);
            rooms[current_room_index].visited = 1;

            if (get_random_event() == 0) {
                encounter_event(get_random_event());
                pause_for_effect();
            }
        } else {
            printf("\nYou've been here before. Choose another room to explore.\n");
        }

        printf("Choose your next action (exit / go to room 0-9): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            printf("You chose to escape the haunted cyberpunk night. Safe travels.\n");
            break;
        } else {
            int next_room_index = atoi(input);
            if (next_room_index >= 0 && next_room_index < MAX_ROOM) {
                current_room_index = next_room_index;
            } else {
                printf("Invalid room number. You stay where you are.\n");
            }
        }
    }

    return 0;
}