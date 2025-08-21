//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: Alan Turing
#include <stdio.h>

int main() {
    int x = 0;
    int y = 0;
    int z = 0;
    int vx = 0;
    int vy = 0;
    int vz = 0;
    int speed = 1;

    printf("Welcome to the space adventure! Your ship is at coordinates (%d, %d, %d). Your ship's velocity is (%d, %d, %d).\n", x, y, z, vx, vy, vz);

    while (1) {
        printf("Enter a command (f: forward, l: left, r: right, b: backward, s: stop, q: quit): ");
        char command[5];
        fgets(command, 5, stdin);

        if (strcmp(command, "f") == 0) {
            vx += speed;
            if (vx >= 10) {
                vx = 10;
            }
        } else if (strcmp(command, "l") == 0) {
            vy -= speed;
            if (vy <= -10) {
                vy = -10;
            }
        } else if (strcmp(command, "r") == 0) {
            vy += speed;
            if (vy >= 10) {
                vy = 10;
            }
        } else if (strcmp(command, "b") == 0) {
            vz -= speed;
            if (vz <= -10) {
                vz = -10;
            }
        } else if (strcmp(command, "s") == 0) {
            vx = 0;
            vy = 0;
            vz = 0;
            speed = 1;
        } else if (strcmp(command, "q") == 0) {
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }

        x += vx;
        y += vy;
        z += vz;

        printf("Your ship is now at coordinates (%d, %d, %d). Your ship's velocity is (%d, %d, %d).\n", x, y, z, vx, vy, vz);
    }

    printf("Goodbye, and thank you for playing the space adventure!\n");

    return 0;
}