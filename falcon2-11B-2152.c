//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char** argv) {
    srand(time(NULL));
    int red = 60;
    int yellow = 30;
    int green = 30;
    int cycle = 0;
    int cycleLength = 120;
    int color = 0;
    int interval = 0;
    int i = 0;
    int j = 0;
    int k = 0;
    
    printf("Welcome to the surrealist traffic light controller!\n");
    printf("The colors of the light will change in a random order and at random times.\n");
    printf("Enjoy the ride!\n");
    
    while (1) {
        color = rand() % 3;
        
        switch (color) {
            case 0:
                printf("The light is red!\n");
                break;
            case 1:
                printf("The light is yellow!\n");
                break;
            case 2:
                printf("The light is green!\n");
                break;
        }
        
        sleep(rand() % cycleLength);
        
        switch (cycle) {
            case 0:
                printf("The light is red!\n");
                break;
            case 1:
                printf("The light is yellow!\n");
                break;
            case 2:
                printf("The light is green!\n");
                break;
        }
        
        cycle++;
        cycle %= 3;
        
        if (cycle == 2) {
            cycle = 0;
        }
    }
    
    return 0;
}