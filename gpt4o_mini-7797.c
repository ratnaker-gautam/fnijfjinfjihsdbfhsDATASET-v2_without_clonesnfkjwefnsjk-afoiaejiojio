//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define GRID_SIZE 10
#define MAX_LOCATIONS 20

typedef struct {
    char name[50];
    int x;
    int y;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int loc_count;
    int current_x;
    int current_y;
} City;

void initialize_city(City *city) {
    city->loc_count = 0;
    city->current_x = 0;
    city->current_y = 0;

    // Add a few locations to the city
    strcpy(city->locations[city->loc_count].name, "Neon Plaza");
    city->locations[city->loc_count].x = 2;
    city->locations[city->loc_count].y = 3;
    city->loc_count++;

    strcpy(city->locations[city->loc_count].name, "Cybernetic Market");
    city->locations[city->loc_count].x = 5;
    city->locations[city->loc_count].y = 7;
    city->loc_count++;

    strcpy(city->locations[city->loc_count].name, "The Back Alley");
    city->locations[city->loc_count].x = 1;
    city->locations[city->loc_count].y = 8;
    city->loc_count++;

    strcpy(city->locations[city->loc_count].name, "Hacker's Den");
    city->locations[city->loc_count].x = 7;
    city->locations[city->loc_count].y = 2;
    city->loc_count++;
}

void print_city(City *city) {
    system("clear"); // Clear the terminal for better visibility
    printf("Current Location: x: %d, y: %d\n", city->current_x, city->current_y);
    printf("Available Locations:\n");
    
    for (int i = 0; i < city->loc_count; i++) {
        printf("- %s at (%d, %d)\n", city->locations[i].name, city->locations[i].x, city->locations[i].y);
    }
    printf("\n");
}

void move_city(City *city, char direction) {
    switch (tolower(direction)) {
        case 'w':
            if (city->current_y > 0)
                city->current_y--;
            break;
        case 's':
            if (city->current_y < GRID_SIZE - 1)
                city->current_y++;
            break;
        case 'a':
            if (city->current_x > 0)
                city->current_x--;
            break;
        case 'd':
            if (city->current_x < GRID_SIZE - 1)
                city->current_x++;
            break;
        default:
            printf("Invalid move. Use W/A/S/D to navigate.\n");
            break;
    }
}

void find_location(City *city, const char *name) {
    for (int i = 0; i < city->loc_count; i++) {
        if (strcasecmp(city->locations[i].name, name) == 0) {
            printf("Navigating to %s...\n", city->locations[i].name);
            city->current_x = city->locations[i].x;
            city->current_y = city->locations[i].y;
            return;
        }
    }
    printf("Location '%s' not found!\n", name);
}

int main() {
    City city;
    char command[50];

    initialize_city(&city);

    while (1) {
        print_city(&city);
        printf("Enter command (move W/A/S/D, find <name>, or exit): ");
        fgets(command, sizeof(command), stdin);
        
        if (strncmp(command, "move", 4) == 0) {
            char move_dir;
            sscanf(command + 5, "%c", &move_dir);
            move_city(&city, move_dir);
        } else if (strncmp(command, "find", 4) == 0) {
            char name[50];
            sscanf(command + 5, "%[^\n]", name);
            find_location(&city, name);
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Shutting down the GPS navigation system. Stay safe in the neon shadows.\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}