//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

void generate_planet_name(char* planet_name);
void generate_exploration_plan(char* exploration_plan);
void print_mission_details(char* mission_name, char* mission_location, char* mission_type, char* mission_description);
void launch_mission(char* mission_name, char* mission_location, char* mission_type, char* mission_description);

int main() {
    // Generate a random planet name
    char planet_name[50];
    generate_planet_name(planet_name);

    // Generate a random exploration plan
    char exploration_plan[100];
    generate_exploration_plan(exploration_plan);

    // Print mission details
    char mission_name[50];
    char mission_location[50];
    char mission_type[50];
    char mission_description[500];

    strcpy(mission_name, "Mission X");
    strcpy(mission_location, "Planet Z");
    strcpy(mission_type, "Exploration");
    strcpy(mission_description, "Discover new life forms on Planet Z.");

    print_mission_details(mission_name, mission_location, mission_type, mission_description);

    // Launch the mission
    launch_mission(mission_name, mission_location, mission_type, mission_description);

    return 0;
}

void generate_planet_name(char* planet_name) {
    // Generate a random planet name
    srand(time(NULL));
    int random_number = rand() % 100;
    int index = 0;
    while (index < 50) {
        int random_char = rand() % 26 + 'A';
        planet_name[index] = random_char;
        index++;
    }
}

void generate_exploration_plan(char* exploration_plan) {
    // Generate a random exploration plan
    srand(time(NULL));
    int random_number = rand() % 100;
    int index = 0;
    while (index < 100) {
        int random_char = rand() % 26 + 'A';
        exploration_plan[index] = random_char;
        index++;
    }
}

void print_mission_details(char* mission_name, char* mission_location, char* mission_type, char* mission_description) {
    // Print mission details
    printf("Mission Name: %s\n", mission_name);
    printf("Mission Location: %s\n", mission_location);
    printf("Mission Type: %s\n", mission_type);
    printf("Mission Description: %s\n", mission_description);
}

void launch_mission(char* mission_name, char* mission_location, char* mission_type, char* mission_description) {
    // Launch the mission
    printf("Launching Mission %s to Planet %s for Exploration...\n", mission_name, mission_location);
    printf("Mission Type: %s\n", mission_type);
    printf("Mission Description: %s\n", mission_description);
}