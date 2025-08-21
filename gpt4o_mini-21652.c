//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

// Function to check if a key has been pressed
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int hit = 0;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    if (read(STDIN_FILENO, &ch, 1) == 1) {
        hit = 1;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return hit;
}

// Function to clear the terminal
void clear_terminal() {
    printf("\033[H\033[J");
}

// Function to draw a circle
void draw_circle() {
    printf("    *****    \n");
    printf("  *       *  \n");
    printf(" *         * \n");
    printf(" *         * \n");
    printf("  *       *  \n");
    printf("    *****    \n");
}

// Function to draw a square
void draw_square() {
    printf(" ********* \n");
    printf("*         *\n");
    printf("*         *\n");
    printf("*         *\n");
    printf(" ********* \n");
}

// Function to draw a triangle
void draw_triangle() {
    printf("     *     \n");
    printf("    ***    \n");
    printf("   *****   \n");
    printf("  *******  \n");
    printf(" ********* \n");
}

// Main function
int main() {
    int shape = 0; // 0 for circle, 1 for square, 2 for triangle
    char *shapes[] = {"Circle", "Square", "Triangle"};

    while (1) {
        clear_terminal();

        // Draw current shape
        switch (shape) {
            case 0:
                draw_circle();
                break;
            case 1:
                draw_square();
                break;
            case 2:
                draw_triangle();
                break;
        }

        printf("\nPress 'n' for next shape (Circle -> Square -> Triangle) or 'q' to quit.\n");

        // Check for key press
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'n') {
                shape = (shape + 1) % 3; // Cycle through shapes
            } else if (ch == 'q') {
                break; // Quit the program
            }
        }

        usleep(100000); // Sleep for a short period to reduce CPU usage
    }

    return 0;
}