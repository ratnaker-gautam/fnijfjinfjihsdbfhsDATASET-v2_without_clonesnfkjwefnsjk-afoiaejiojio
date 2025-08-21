//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the colors
#define RED "\033[31m"
#define YELLOW "\033[33m"
#define GREEN "\033[32m"
#define RESET "\033[0m"

// Define the states
#define STATE_RED 0
#define STATE_YELLOW 1
#define STATE_GREEN 2


#define DELAY 1

int is_red = 0, is_yellow = 0, is_green = 0;

int main()
{
    // Initialize the traffic light
    int state = STATE_RED;

    // Main loop 
    while (1)
    {
        // Update the traffic light state
        switch (state)
        {
            case STATE_RED:
                is_red = 1;
                is_yellow = 0;
                is_green = 0;
                break;

            case STATE_YELLOW:
                is_red = 0;
                is_yellow = 1;
                is_green = 0;
                break;

            case STATE_GREEN:
                is_red = 0;
                is_yellow = 0;
                is_green = 1;
                state = STATE_RED;
        }
        
        system("clear");
        
        // Display the traffic light
        printf("~~~  Cyberpunk Traffic Light Controller  ~~~\n\n");
        printf("                                    __                                    \n");
        printf("                                   /  \\                                   \n");
        printf("                                  |    |                                  \n");
        if(is_red)
          printf("                          .........._\_|_/..........                         \n");
        else
          printf("                          ..........| | |..........                         \n");

        if(is_yellow)
          printf("                          |#######| | |#######|                         \n");
        else
          printf("                          |#######|   |#######|                         \n");
        
        if(is_green)
          printf("                          |_______|   |_______|                         \n");
        else
          printf("                          |_______| _ |_______|                         \n");
        printf("                                  |    |                                  \n");
        printf("                                   \\__/                                  \n");
        printf("\n\nPress 'q' to quit\n");

        // Wait for the next state
        usleep(DELAY * 1000000);
    }

    return 0;
}