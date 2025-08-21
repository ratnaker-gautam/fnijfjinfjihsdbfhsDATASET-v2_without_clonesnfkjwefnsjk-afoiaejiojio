//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

// Define drone actions
typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN,
    TAKEOFF,
    LAND,
    QUIT,
    NONE
} Action;

// Function to print current action
void display_action(Action action) {
    switch (action) {
        case FORWARD: printw("Drone is moving FORWARD\n"); break;
        case BACKWARD: printw("Drone is moving BACKWARD\n"); break;
        case LEFT: printw("Drone is moving LEFT\n"); break;
        case RIGHT: printw("Drone is moving RIGHT\n"); break;
        case UP: printw("Drone is moving UP\n"); break;
        case DOWN: printw("Drone is moving DOWN\n"); break;
        case TAKEOFF: printw("Drone is TAKING OFF\n"); break;
        case LAND: printw("Drone is LANDING\n"); break;
        case QUIT: printw("Exiting remote control...\n"); break;
        default: break;
    }
    refresh();
}

int main() {
    // Initialize ncurses
    initscr();
    cbreak(); // Disable line buffering
    noecho(); // Don't echo input
    keypad(stdscr, TRUE); // Enable special keys capture

    // Introduction
    printw("Drone Remote Control\n");
    printw("Use the following keys:\n");
    printw("  W: Forward\n");
    printw("  S: Backward\n");
    printw("  A: Left\n");
    printw("  D: Right\n");
    printw("  U: Up\n");
    printw("  J: Down\n");
    printw("  T: Takeoff\n");
    printw("  L: Land\n");
    printw("  Q: Quit\n");
    refresh();

    Action current_action = NONE;

    while (current_action != QUIT) {
        // Wait for user input
        int ch = getch();

        // Process input
        switch (ch) {
            case 'w': current_action = FORWARD; break;
            case 's': current_action = BACKWARD; break;
            case 'a': current_action = LEFT; break;
            case 'd': current_action = RIGHT; break;
            case 'u': current_action = UP; break;
            case 'j': current_action = DOWN; break;
            case 't': current_action = TAKEOFF; break;
            case 'l': current_action = LAND; break;
            case 'q': current_action = QUIT; break;
            default: current_action = NONE; break;
        }

        // Display the action
        display_action(current_action);

        // Simulate a brief delay to reduce spam
        usleep(500000); // Sleep for 500 milliseconds
    }

    // Clean up
    endwin(); // End ncurses mode
    return 0;
}