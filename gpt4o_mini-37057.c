//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define CITY_WIDTH 20
#define CITY_HEIGHT 10

typedef struct {
    char name[30];
    int height; // height of the building
    char type[15]; // residential, commercial, industrial
} Building;

typedef struct {
    Building buildings[CITY_WIDTH][CITY_HEIGHT];
} City;

void initializeCity(City* city) {
    char* types[] = { "Residential", "Commercial", "Industrial" };
    for (int i = 0; i < CITY_WIDTH; i++) {
        for (int j = 0; j < CITY_HEIGHT; j++) {
            snprintf(city->buildings[i][j].name, sizeof(city->buildings[i][j].name), "Building-%d%d", i, j);
            city->buildings[i][j].height = rand() % 20 + 1; // Height between 1 to 20
            strcpy(city->buildings[i][j].type, types[rand() % 3]);
        }
    }
}

void displayCity(City city) {
    printf("\033[1;36mCyberpunk City Visualization:\033[0m\n");
    for (int j = CITY_HEIGHT - 1; j >= 0; j--) {
        for (int i = 0; i < CITY_WIDTH; i++) {
            Building b = city.buildings[i][j];
            if (b.height > 0) {
                printf("\033[1;34m%s\033[0m(%d)", b.type[0], b.height); // Colorful display for buildings
            } else {
                printf("        "); // Empty space
            }
            printf("  ");
        }
        printf("\n");
    }
}

void displayBuildingDetails(City city, int x, int y) {
    Building b = city.buildings[x][y];
    printf("\n\033[1;33mBuilding Details:\033[0m\n");
    printf("Name: %s\n", b.name);
    printf("Height: %d\n", b.height);
    printf("Type: %s\n\n", b.type);
}

void simulateUrbanLife(City* city) {
    printf("\033[1;35mSimulating urban life... \033[0m\n");
    for (int t = 0; t < 5; t++) {
        sleep(1);
        printf("Time: %d seconds...\n", t + 1);
        for (int i = 0; i < CITY_WIDTH; i++) {
            for (int j = 0; j < CITY_HEIGHT; j++) {
                city->buildings[i][j].height += (rand() % 3) - 1; // Random height growth/shrinkage
                if (city->buildings[i][j].height < 0) {
                    city->buildings[i][j].height = 0; // No negative height
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    City city;
    
    initializeCity(&city);
    displayCity(city);
    
    int x, y;
    printf("\nCheck details of a building! Input coordinates (x y): ");
    scanf("%d %d", &x, &y);
    if (x >= 0 && x < CITY_WIDTH && y >= 0 && y < CITY_HEIGHT) {
        displayBuildingDetails(city, x, y);
    } else {
        printf("Invalid coordinates!\n");
    }
    
    simulateUrbanLife(&city);
    displayCity(city);
    
    return 0;
}