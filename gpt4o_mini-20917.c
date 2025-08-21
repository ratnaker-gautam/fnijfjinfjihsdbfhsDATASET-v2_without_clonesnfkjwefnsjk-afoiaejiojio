//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>  // For usleep function

#define WIDTH 80
#define HEIGHT 20
#define NUM_CYBERNETIC_ORGANISMS 5

typedef struct {
    double x, y;
    double speedX, speedY;
} Organism;

void initOrganisms(Organism* orgs) {
    for(int i = 0; i < NUM_CYBERNETIC_ORGANISMS; i++) {
        orgs[i].x = rand() % WIDTH;
        orgs[i].y = rand() % HEIGHT;
        orgs[i].speedX = (rand() % 200 - 100) / 100.0;  // Speed between -1 and +1
        orgs[i].speedY = (rand() % 200 - 100) / 100.0;  // Speed between -1 and +1
    }
}

void updateOrganisms(Organism* orgs) {
    for(int i = 0; i < NUM_CYBERNETIC_ORGANISMS; i++) {
        orgs[i].x += orgs[i].speedX;
        orgs[i].y += orgs[i].speedY;
        
        // Wrap around if outside bounds
        if(orgs[i].x < 0) orgs[i].x += WIDTH;
        if(orgs[i].x >= WIDTH) orgs[i].x -= WIDTH;
        if(orgs[i].y < 0) orgs[i].y += HEIGHT;
        if(orgs[i].y >= HEIGHT) orgs[i].y -= HEIGHT;
    }
}

void render(Organism* orgs) {
    char screen[HEIGHT][WIDTH];
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }

    // Place organisms on the screen
    for(int i = 0; i < NUM_CYBERNETIC_ORGANISMS; i++) {
        int x = (int)orgs[i].x;
        int y = (int)orgs[i].y;
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            screen[y][x] = 'O';
        }
    }

    // Draw the framebuffer to the terminal
    printf("\033[H\033[J");  // Clear the screen
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    Organism organisms[NUM_CYBERNETIC_ORGANISMS];
    
    initOrganisms(organisms);

    while(1) {
        updateOrganisms(organisms);
        render(organisms);
        usleep(200000);  // 200 ms for smooth movement
    }

    return 0;
}