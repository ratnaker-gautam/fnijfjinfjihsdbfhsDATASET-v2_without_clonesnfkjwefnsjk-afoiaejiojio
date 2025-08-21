//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
    char direction; // 'N', 'E', 'S', 'W'
} RC_Vehicle;

void print_grid(RC_Vehicle *vehicle);
void move_forward(RC_Vehicle *vehicle);
void move_backward(RC_Vehicle *vehicle);
void turn_left(RC_Vehicle *vehicle);
void turn_right(RC_Vehicle *vehicle);
int kbhit(void);
char getch(void);

int main() {
    RC_Vehicle vehicle = {GRID_SIZE/2, GRID_SIZE/2, 'N'};
    char command;

    printf("Remote Control Vehicle Simulation\n");
    printf("Controls:\n");
    printf("  W - Forward\n");
    printf("  S - Backward\n");
    printf("  A - Turn Left\n");
    printf("  D - Turn Right\n");
    printf("  Q - Quit\n");

    // Clear the screen
    printf("\033[H\033[J");

    while (1) {
        print_grid(&vehicle);
        if (kbhit()) {
            command = getch();
            if (command == 'q' || command == 'Q') {
                break;
            } else if (command == 'w' || command == 'W') {
                move_forward(&vehicle);
            } else if (command == 's' || command == 'S') {
                move_backward(&vehicle);
            } else if (command == 'a' || command == 'A') {
                turn_left(&vehicle);
            } else if (command == 'd' || command == 'D') {
                turn_right(&vehicle);
            }
        }
        usleep(100000); // Sleep for 100ms
    }

    printf("Simulation ended.\n");
    return 0;
}

void print_grid(RC_Vehicle *vehicle) {
    printf("\033[H\033[J"); // Clear screen

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == vehicle->y && j == vehicle->x) {
                printf("%c ", vehicle->direction);
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void move_forward(RC_Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': if (vehicle->y > 0) vehicle->y--; break;
        case 'E': if (vehicle->x < GRID_SIZE - 1) vehicle->x++; break;
        case 'S': if (vehicle->y < GRID_SIZE - 1) vehicle->y++; break;
        case 'W': if (vehicle->x > 0) vehicle->x--; break;
    }
}

void move_backward(RC_Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': if (vehicle->y < GRID_SIZE - 1) vehicle->y++; break;
        case 'E': if (vehicle->x > 0) vehicle->x--; break;
        case 'S': if (vehicle->y > 0) vehicle->y--; break;
        case 'W': if (vehicle->x < GRID_SIZE - 1) vehicle->x++; break;
    }
}

void turn_left(RC_Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': vehicle->direction = 'W'; break;
        case 'E': vehicle->direction = 'N'; break;
        case 'S': vehicle->direction = 'E'; break;
        case 'W': vehicle->direction = 'S'; break;
    }
}

void turn_right(RC_Vehicle *vehicle) {
    switch (vehicle->direction) {
        case 'N': vehicle->direction = 'E'; break;
        case 'E': vehicle->direction = 'S'; break;
        case 'S': vehicle->direction = 'W'; break;
        case 'W': vehicle->direction = 'N'; break;
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

char getch(void) {
    int ch;
    struct termios oldt, newt;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    return ch;
}