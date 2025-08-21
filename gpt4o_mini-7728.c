//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ENCOUNTERS 5
#define ROOM_NAME_LENGTH 32
#define MAX_DETECTIVES 3

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char encounters[MAX_ENCOUNTERS][ROOM_NAME_LENGTH];
    int encounter_count;
} Room;

typedef struct {
    char name[ROOM_NAME_LENGTH];
    int collected_clues;
} Detective;

Room rooms[MAX_ROOMS];
Detective detectives[MAX_DETECTIVES];
int total_rooms;

void generate_rooms() {
    const char *room_names[] = {
        "Baker Street", "Scotland Yard", "The Crime Scene", 
        "The Tea Room", "The Alleyway", "The Museum",
        "The Inspective Office", "The Library", "The Pub", "The Train Station"
    };

    total_rooms = rand() % MAX_ROOMS + 5; // Between 5 and 10 rooms
    for (int i = 0; i < total_rooms; i++) {
        strcpy(rooms[i].name, room_names[rand() % (sizeof(room_names) / sizeof(room_names[0]))]);
        rooms[i].encounter_count = rand() % (MAX_ENCOUNTERS + 1);
        for (int j = 0; j < rooms[i].encounter_count; j++) {
            sprintf(rooms[i].encounters[j], "Clue %d", rand() % 100);
        }
    }
}

void generate_detectives() {
    const char *detective_names[] = {
        "Sherlock Holmes", "John Watson", "Inspector Lestrade"
    };
    for (int i = 0; i < MAX_DETECTIVES; i++) {
        strcpy(detectives[i].name, detective_names[i]);
        detectives[i].collected_clues = 0;
    }
}

void show_rooms() {
    for (int i = 0; i < total_rooms; i++) {
        printf("Room: %s\n", rooms[i].name);
        printf("Encounters:\n");
        for (int j = 0; j < rooms[i].encounter_count; j++) {
            printf("\t%s\n", rooms[i].encounters[j]);
        }
        printf("\n");
    }
}

void solve_mystery() {
    printf("Choose your detective:\n");
    for (int i = 0; i < MAX_DETECTIVES; i++) {
        printf("%d. %s\n", i + 1, detectives[i].name);
    }
    
    int choice;
    printf("Enter detective number: ");
    scanf("%d", &choice);
    
    if (choice < 1 || choice > MAX_DETECTIVES) {
        printf("Invalid choice. Exiting...\n");
        return;
    }

    Detective *chosen_detective = &detectives[choice - 1];
    
    for (int i = 0; i < total_rooms; i++) {
        printf("You are in %s.\n", rooms[i].name);
        for (int j = 0; j < rooms[i].encounter_count; j++) {
            printf("Found: %s\n", rooms[i].encounters[j]);
            chosen_detective->collected_clues++;
        }
        printf("\n");
    }
    
    printf("%s has collected %d clues!\n", chosen_detective->name, chosen_detective->collected_clues);
}

int main() {
    srand(time(NULL));
    
    generate_rooms();
    generate_detectives();
    
    printf("Welcome to the Sherlock Holmes Rogue-like Mystery Solver!\n");
    show_rooms();
    solve_mystery();

    return 0;
}