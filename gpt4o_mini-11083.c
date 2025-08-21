//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SURVIVORS 100
#define MAX_NAME_LENGTH 50
#define MAX_ITEMS 10
#define MAX_MISSIONS 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int supplies;
} Survivor;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int difficulty;
} Mission;

Survivor survivors[MAX_SURVIVORS];
Mission missions[MAX_MISSIONS];

int survivor_count = 0;
int mission_count = 0;

void add_survivor(const char* name, int health, int supplies) {
    if (survivor_count < MAX_SURVIVORS) {
        strcpy(survivors[survivor_count].name, name);
        survivors[survivor_count].health = health;
        survivors[survivor_count].supplies = supplies;
        survivor_count++;
    } else {
        printf("Maximum number of survivors reached.\n");
    }
}

void add_mission(const char* name, int difficulty) {
    if (mission_count < MAX_MISSIONS) {
        strcpy(missions[mission_count].name, name);
        missions[mission_count].difficulty = difficulty;
        mission_count++;
    } else {
        printf("Maximum number of missions reached.\n");
    }
}

void show_survivors(int index) {
    if (index < survivor_count) {
        printf("Survivor %d: Name: %s, Health: %d, Supplies: %d\n",
               index + 1,
               survivors[index].name,
               survivors[index].health,
               survivors[index].supplies);
        show_survivors(index + 1); // Recursive call
    }
}

void show_missions(int index) {
    if (index < mission_count) {
        printf("Mission %d: Name: %s, Difficulty: %d\n",
               index + 1,
               missions[index].name,
               missions[index].difficulty);
        show_missions(index + 1); // Recursive call
    }
}

int mission_success(int survivor_index, int mission_index) {
    return (survivors[survivor_index].health + survivors[survivor_index].supplies) >= missions[mission_index].difficulty;
}

void embark_on_mission(int survivor_index, int mission_index) {
    if (mission_success(survivor_index, mission_index)) {
        printf("%s successfully completed the mission: %s!\n",
               survivors[survivor_index].name,
               missions[mission_index].name);
        // Simulate gaining supplies
        survivors[survivor_index].supplies += 5;
    } else {
        printf("%s failed the mission: %s...\n", 
               survivors[survivor_index].name, 
               missions[mission_index].name);
        survivors[survivor_index].health -= 10; // Health decreases
    }
}

void attempt_missions_recursively(int survivor_index, int mission_index) {
    if (mission_index < mission_count) {
        embark_on_mission(survivor_index, mission_index);
        attempt_missions_recursively(survivor_index, mission_index + 1); // Recursive call for next mission
    }
}

int main() {
    add_survivor("Alice", 50, 20);
    add_survivor("Bob", 40, 15);
    add_survivor("Charlie", 75, 10);

    add_mission("Scavenge Supplies", 25);
    add_mission("Find Shelter", 30);
    add_mission("Rescue Other Survivors", 50);
    
    printf("Our brave survivors:\n");
    show_survivors(0);

    printf("\nAvailable missions:\n");
    show_missions(0);

    for (int i = 0; i < survivor_count; i++) {
        printf("\n%s's turn to embark on missions:\n", survivors[i].name);
        attempt_missions_recursively(i, 0);
    }

    printf("\nFinal status of survivors:\n");
    show_survivors(0);

    return 0;
}