//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAP_WIDTH 100
#define MAP_HEIGHT 100
#define NUM_SURVIVORS 100
#define NUM_DAYS 100

// Data structures
typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int health;
    int food;
    int water;
} Survivor;

typedef struct {
    int temperature;
    int precipitation;
    int windSpeed;
} Weather;

// Functions
void generateMap(int map[MAP_WIDTH][MAP_HEIGHT]);
void placeSurvivors(Survivor survivors[NUM_SURVIVORS], int map[MAP_WIDTH][MAP_HEIGHT]);
void simulateDay(Survivor survivors[NUM_SURVIVORS], int map[MAP_WIDTH][MAP_HEIGHT], Weather weather);
void updateWeather(Weather *weather);
void printMap(int map[MAP_WIDTH][MAP_HEIGHT]);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the map
    int map[MAP_WIDTH][MAP_HEIGHT];
    generateMap(map);

    // Place the survivors
    Survivor survivors[NUM_SURVIVORS];
    placeSurvivors(survivors, map);

    // Simulate the days
    Weather weather;
    for (int day = 0; day < NUM_DAYS; day++) {
        simulateDay(survivors, map, weather);
        updateWeather(&weather);
        printMap(map);
    }

    return 0;
}

// Function to generate the map
void generateMap(int map[MAP_WIDTH][MAP_HEIGHT]) {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            map[i][j] = 0; // 0 = clear, 1 = obstacle
        }
    }

    // Add some obstacles
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT / 10; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        map[x][y] = 1;
    }
}

// Function to place the survivors
void placeSurvivors(Survivor survivors[NUM_SURVIVORS], int map[MAP_WIDTH][MAP_HEIGHT]) {
    for (int i = 0; i < NUM_SURVIVORS; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        while (map[x][y] == 1) {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        }
        survivors[i].position.x = x;
        survivors[i].position.y = y;
        survivors[i].health = 100;
        survivors[i].food = 100;
        survivors[i].water = 100;
    }
}

// Function to simulate a day
void simulateDay(Survivor survivors[NUM_SURVIVORS], int map[MAP_WIDTH][MAP_HEIGHT], Weather weather) {
    // Update the survivors' positions
    for (int i = 0; i < NUM_SURVIVORS; i++) {
        // Move the survivor in a random direction
        int direction = rand() % 4;
        switch (direction) {
            case 0: // Up
                survivors[i].position.y--;
                break;
            case 1: // Down
                survivors[i].position.y++;
                break;
            case 2: // Left
                survivors[i].position.x--;
                break;
            case 3: // Right
                survivors[i].position.x++;
                break;
        }

        // Check if the survivor has hit an obstacle
        if (map[survivors[i].position.x][survivors[i].position.y] == 1) {
            // Move the survivor back to their previous position
            switch (direction) {
                case 0: // Up
                    survivors[i].position.y++;
                    break;
                case 1: // Down
                    survivors[i].position.y--;
                    break;
                case 2: // Left
                    survivors[i].position.x++;
                    break;
                case 3: // Right
                    survivors[i].position.x--;
                    break;
            }
        }

        // Update the survivor's stats
        survivors[i].health -= 1; // Survivors lose health every day
        survivors[i].food -= 1; // Survivors lose food every day
        survivors[i].water -= 1; // Survivors lose water every day

        // Check if the survivor has died
        if (survivors[i].health <= 0 || survivors[i].food <= 0 || survivors[i].water <= 0) {
            // Remove the survivor from the map
            map[survivors[i].position.x][survivors[i].position.y] = 0;
        }
    }
}

// Function to update the weather
void updateWeather(Weather *weather) {
    // Change the weather randomly
    weather->temperature += (rand() % 5) - 2;
    weather->precipitation += (rand() % 5) - 2;
    weather->windSpeed += (rand() % 5) - 2;

    // Clamp the weather values within a reasonable range
    if (weather->temperature < -50) {
        weather->temperature = -50;
    } else if (weather->temperature > 50) {
        weather->temperature = 50;
    }
    if (weather->precipitation < 0) {
        weather->precipitation = 0;
    } else if (weather->precipitation > 100) {
        weather->precipitation = 100;
    }
    if (weather->windSpeed < 0) {
        weather->windSpeed = 0;
    } else if (weather->windSpeed > 100) {
        weather->windSpeed = 100;
    }
}

// Function to print the map
void printMap(int map[MAP_WIDTH][MAP_HEIGHT]) {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            printf("%c", map[i][j] == 0 ? '.' : '#');
        }
        printf("\n");
    }
}