//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10

typedef enum { UP, DOWN, LEFT, RIGHT, STOP } Direction;

typedef struct {
    int x;
    int y;
    Direction dir;
} Robot;

Robot robot;

void initialize_robot() {
    robot.x = GRID_SIZE / 2;
    robot.y = GRID_SIZE / 2;
    robot.dir = STOP;
}

void print_grid() {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.y && j == robot.x) {
                printf("R ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("Controls: W(UP), S(DOWN), A(LEFT), D(RIGHT), X(EXIT)\n");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int result;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    result = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(result == -1) return 0; // No input
    else return 1; // Input available
}

void update_robot_position() {
    switch (robot.dir) {
        case UP: robot.y = (robot.y > 0) ? robot.y - 1 : 0; break;
        case DOWN: robot.y = (robot.y < GRID_SIZE - 1) ? robot.y + 1 : GRID_SIZE - 1; break;
        case LEFT: robot.x = (robot.x > 0) ? robot.x - 1 : 0; break;
        case RIGHT: robot.x = (robot.x < GRID_SIZE - 1) ? robot.x + 1 : GRID_SIZE - 1; break;
        case STOP: break; // Do nothing
    }
}

void change_direction(char input) {
    switch (input) {
        case 'w': case 'W': robot.dir = UP; break;
        case 's': case 'S': robot.dir = DOWN; break;
        case 'a': case 'A': robot.dir = LEFT; break;
        case 'd': case 'D': robot.dir = RIGHT; break;
        case 'x': case 'X': robot.dir = STOP; break;
        default: break;
    }
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("\nExiting gracefully...\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler);
    initialize_robot();
    
    while (1) {
        print_grid();
        if (kbhit()) {
            char input = getchar();
            change_direction(input);
        }
        update_robot_position();
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}