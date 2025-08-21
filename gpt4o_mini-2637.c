//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define GRID_SIZE 10
#define MOVE_STEP 1
#define SLEEP_TIME 200000 // microseconds

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char name[30];
    pthread_t thread;
    int running;
} Robot;

void* move_robot(void* arg) {
    Robot* robot = (Robot*)arg;
    char* directions[] = {"UP", "DOWN", "LEFT", "RIGHT"};

    while (robot->running) {
        int move_dir = rand() % 4;
        switch (move_dir) {
            case 0: // UP
                if (robot->pos.y < GRID_SIZE - 1)
                    robot->pos.y += MOVE_STEP;
                break;
            case 1: // DOWN
                if (robot->pos.y > 0)
                    robot->pos.y -= MOVE_STEP;
                break;
            case 2: // LEFT
                if (robot->pos.x > 0)
                    robot->pos.x -= MOVE_STEP;
                break;
            case 3: // RIGHT
                if (robot->pos.x < GRID_SIZE - 1)
                    robot->pos.x += MOVE_STEP;
                break;
        }
        printf("%s moved to: [%d, %d] - Direction: %s\n", robot->name, robot->pos.x, robot->pos.y, directions[move_dir]);
        usleep(SLEEP_TIME);
    }
    return NULL;
}

void init_robot(Robot *robot, const char *name) {
    strcpy(robot->name, name);
    robot->pos.x = rand() % GRID_SIZE;
    robot->pos.y = rand() % GRID_SIZE;
    robot->running = 1;

    printf("%s has been initialized at [%d, %d]\n", robot->name, robot->pos.x, robot->pos.y);
}

void cleanup_robot(Robot *robot) {
    robot->running = 0;
    pthread_join(robot->thread, NULL);
    printf("%s has shut down.\n", robot->name);
}

void start_robot(Robot *robot) {
    if (pthread_create(&robot->thread, NULL, move_robot, robot)) {
        fprintf(stderr, "Error creating thread for %s\n", robot->name);
        exit(EXIT_FAILURE);
    }
}

void display_grid(Robot* robots, int robot_count) {
    char grid[GRID_SIZE][GRID_SIZE] = { ' ' };

    for (int i = 0; i < robot_count; i++) {
        grid[robots[i].pos.y][robots[i].pos.x] = robots[i].name[0]; // Just first letter as representation
    }

    printf("\nCurrent Robot Positions:\n");
    for (int i = GRID_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("[%c]", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    
    int robot_count = 3;
    Robot robots[robot_count];
    
    init_robot(&robots[0], "CyberBot 1");
    init_robot(&robots[1], "CyberBot 2");
    init_robot(&robots[2], "CyberBot 3");

    for (int i = 0; i < robot_count; i++) {
        start_robot(&robots[i]);
    }

    for (int step = 0; step < 10; step++) {
        display_grid(robots, robot_count);
        usleep(500000); // Delay between grid updates
    }

    for (int i = 0; i < robot_count; i++) {
        cleanup_robot(&robots[i]);
    }

    return 0;
}