//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_PEDESTRIANS 50
#define TOWN_SQUARE_WIDTH 10
#define TOWN_SQUARE_HEIGHT 10

typedef enum {KNIGHT, MERCHANT} PedestrianType;

typedef struct {
    int x;
    int y;
    PedestrianType type;
} Pedestrian;

void init_pedestrians(Pedestrian pedestrians[], int count) {
    for (int i = 0; i < count; i++) {
        pedestrians[i].x = rand() % TOWN_SQUARE_WIDTH;
        pedestrians[i].y = rand() % TOWN_SQUARE_HEIGHT;
        pedestrians[i].type = rand() % 2 ? KNIGHT : MERCHANT;
    }
}

void move_pedestrian(Pedestrian *p) {
    int direction = rand() % 4; // 0: up, 1: down, 2: left, 3: right
    switch(direction) {
        case 0: // Move up
            if (p->y > 0) p->y--;
            break;
        case 1: // Move down
            if (p->y < TOWN_SQUARE_HEIGHT - 1) p->y++;
            break;
        case 2: // Move left
            if (p->x > 0) p->x--;
            break;
        case 3: // Move right
            if (p->x < TOWN_SQUARE_WIDTH - 1) p->x++;
            break;
    }
}

void display_town_square(Pedestrian pedestrians[], int count) {
    char town[TOWN_SQUARE_HEIGHT][TOWN_SQUARE_WIDTH];
    
    // Initialize the town square
    for (int i = 0; i < TOWN_SQUARE_HEIGHT; i++)
        for (int j = 0; j < TOWN_SQUARE_WIDTH; j++)
            town[i][j] = '.';

    // Place pedestrians
    for (int i = 0; i < count; i++) {
        if (pedestrians[i].type == KNIGHT)
            town[pedestrians[i].y][pedestrians[i].x] = 'K'; // Knight
        else
            town[pedestrians[i].y][pedestrians[i].x] = 'M'; // Merchant
    }
    
    // Display the town square
    printf("\n** Town Square **\n");
    for (int i = 0; i < TOWN_SQUARE_HEIGHT; i++) {
        for (int j = 0; j < TOWN_SQUARE_WIDTH; j++) {
            printf("%c ", town[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    
    Pedestrian pedestrians[MAX_PEDESTRIANS];
    int total_pedestrians = rand() % MAX_PEDESTRIANS + 1; // Random number of pedestrians
    
    // Initialize pedestrians
    init_pedestrians(pedestrians, total_pedestrians);

    // Simulate traffic flow
    for (int step = 0; step < 10; step++) {
        display_town_square(pedestrians, total_pedestrians);
        
        for (int i = 0; i < total_pedestrians; i++) {
            move_pedestrian(&pedestrians[i]);
        }
        
        // Sleep for a second to simulate time passing
        sleep(1);
    }

    printf("The town square simulation has ended!\n");
    return 0;
}