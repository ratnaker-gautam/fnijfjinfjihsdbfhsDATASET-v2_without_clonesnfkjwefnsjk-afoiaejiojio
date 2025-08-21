//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>

// Global variables
int running = 1;

// Function to handle Ctrl-C
void sigint_handler(int sig)
{
    printf("\nExiting...\n");
    running = 0;
}

// Function to get character from stdin without echo
char getch()
{
    char c;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return c;
}

// Main function
int main()
{
    // Set up signal handler
    signal(SIGINT, sigint_handler);

    // Initialize vehicle state
    int speed = 0;
    int direction = 0;

    // Main loop
    while (running)
    {
        // Get character from stdin
        char c = getch();

        // Handle input
        switch (c)
        {
        case 'w':
            speed++;
            break;
        case 's':
            speed--;
            break;
        case 'a':
            direction--;
            break;
        case 'd':
            direction++;
            break;
        case 'q':
            running = 0;
            break;
        }

        // Update vehicle state
        speed = speed > 10 ? 10 : speed < 0 ? 0 : speed;
        direction = direction > 360 ? 0 : direction < 0 ? 360 : direction;

        // Print vehicle state
        printf("Speed: %d\n", speed);
        printf("Direction: %d\n", direction);
    }

    return 0;
}