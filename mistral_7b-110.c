//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>

#define VEHICLE_FILE "/dev/vehicle_sim"

struct command {
    int id;
    char direction;
    int speed;
};

void send_command(int fd, struct command cmd) {
    char buffer[10];
    sprintf(buffer, "%d,%c,%d\n", cmd.id, cmd.direction, cmd.speed);
    write(fd, buffer, strlen(buffer));
}

int main() {
    int fd, i;
    struct command cmd;

    if ((fd = open(VEHICLE_FILE, O_RDWR)) < 0) {
        perror("Error opening vehicle file");
        exit(EXIT_FAILURE);
    }

    srand(time(NULL));

    printf("Remote Control Vehicle Simulation\n");
    printf("Use the following keys to control the vehicle:\n");
    printf("  w : Forward\n");
    printf("  s : Reverse\n");
    printf("  a : Left\n");
    printf("  d : Right\n");
    printf("  q : Quit\n");

    while (1) {
        cmd.id = getchar();

        switch (cmd.id) {
            case 'w':
                cmd.direction = 'F';
                cmd.speed = rand() % 5 + 1;
                break;
            case 's':
                cmd.direction = 'B';
                cmd.speed = rand() % 5 + 1;
                break;
            case 'a':
                cmd.direction = 'L';
                cmd.speed = rand() % 3 + 1;
                break;
            case 'd':
                cmd.direction = 'R';
                cmd.speed = rand() % 3 + 1;
                break;
            case 'q':
                close(fd);
                return EXIT_SUCCESS;
            default:
                printf("Invalid command\n");
                continue;
        }

        send_command(fd, cmd);
        printf("Command sent: %c, %d\n", cmd.direction, cmd.speed);

        usleep(100000); // Delay between commands to avoid flooding the device
    }

    close(fd);
    return EXIT_SUCCESS;
}