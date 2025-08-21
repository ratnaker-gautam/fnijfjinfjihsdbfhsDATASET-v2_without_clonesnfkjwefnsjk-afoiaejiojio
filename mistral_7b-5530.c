//MISTRAL-7B DATASET v1.0 Category: Robot movement control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    float x, y, theta;
} Position;

void print_position(Position p) {
    printf("Position: X = %.2f, Y = %.2f, Theta = %.2f degrees\n", p.x, p.y, p.theta * 180 / PI);
}

void read_command() {
    char command[10];
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = '\0';
    if (strcmp(command, "move_forward") == 0) {
        printf("Moving forward...\n");
    } else if (strcmp(command, "turn_left") == 0) {
        printf("Turning left...\n");
    } else if (strcmp(command, "turn_right") == 0) {
        printf("Turning right...\n");
    } else if (strcmp(command, "stop") == 0) {
        printf("Stopping...\n");
    } else {
        printf("Invalid command: %s\n", command);
    }
}

void move_robot(Position* p, float distance, float angle) {
    float dx = distance * cos(p->theta * PI / 180);
    float dy = distance * sin(p->theta * PI / 180);
    p->x += dx;
    p->y += dy;
    p->theta += angle;
}

int main() {
    Position p = {0.0, 0.0, 0.0};

    while (1) {
        read_command();
        char command[10];
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';

        if (strcmp(command, "get_position") == 0) {
            print_position(p);
        } else {
            float distance, angle;
            sscanf(command, "move_forward %.2f, turn_left %.2f, turn_right %.2f, stop", &distance, &angle, &angle);
            move_robot(&p, distance, angle);
        }
    }

    return 0;
}