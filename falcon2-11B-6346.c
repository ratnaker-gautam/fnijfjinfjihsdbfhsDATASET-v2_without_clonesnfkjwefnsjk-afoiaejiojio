//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0)); // seed random number generator
    
    printf("Welcome to the Procedural Space Adventure!\n");
    printf("Your ship has been sent to explore the galaxy, but beware, there are dangers lurking in the void.\n");
    
    int shipX = 0;
    int shipY = 0;
    
    while (1) {
        printf("\nYou are at position (%d, %d).\n", shipX, shipY);
        
        int x = rand() % 100;
        int y = rand() % 100;
        int z = rand() % 100;
        
        printf("You encounter a %s object at position (%d, %d, %d).\n", (rand() % 3 == 0)? "planet" : (rand() % 3 == 1)? "star" : "asteroid");
        
        if (x == 0 && y == 0 && z == 0) {
            printf("It's a black hole! You are sucked in and destroyed.\n");
            break;
        }
        
        if (rand() % 3 == 0) {
            printf("It's a planet! You land on it and discover a treasure chest.\n");
            printf("You win! You have found the treasure and escaped the black hole.\n");
            break;
        }
        
        if (rand() % 3 == 1) {
            printf("It's a star! You get close and are incinerated.\n");
            printf("You lose! You have been incinerated by the star.\n");
            break;
        }
        
        if (rand() % 3 == 2) {
            printf("It's an asteroid! You smash into it and are destroyed.\n");
            printf("You lose! You have been destroyed by the asteroid.\n");
            break;
        }
        
        printf("You continue your journey.\n");
        
        shipX = shipX + x;
        shipY = shipY + y;
    }
    
    return 0;
}