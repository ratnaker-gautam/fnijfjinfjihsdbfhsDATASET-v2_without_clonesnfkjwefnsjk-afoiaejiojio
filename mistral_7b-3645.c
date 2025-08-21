//MISTRAL-7B DATASET v1.0 Category: Drone Remote Control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>

#define DRONE_MEM_ADDR 0x10000000
#define DRONE_CMD_SIZE 32

typedef struct {
    float x, y, z;
    int roll, pitch, yaw;
} DroneCmd;

int main(int argc, char *argv[]) {
    int fd;
    DroneCmd *cmd_ptr;
    float x, y, z;
    int roll, pitch, yaw;

    if ((fd = open("/dev/mem", O_RDWR | O_SYNC)) < 0) {
        perror("Failed to open /dev/mem");
        return 1;
    }

    cmd_ptr = (DroneCmd *) mmap(NULL, DRONE_CMD_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, DRONE_MEM_ADDR);
    if (cmd_ptr == MAP_FAILED) {
        perror("Failed to map memory");
        close(fd);
        return 1;
    }

    srand(time(NULL));

    while (1) {
        x = sin(M_PI / 4.0 + 2.0 * M_PI * rand() / RAND_MAX) * 5.0;
        y = cos(M_PI / 4.0 + 2.0 * M_PI * rand() / RAND_MAX) * 5.0;
        z = 2.0 + 3.0 * sin(M_PI * rand() / RAND_MAX);
        roll = rand() % 360;
        pitch = rand() % 180;
        yaw = rand() % 360;

        cmd_ptr->x = x;
        cmd_ptr->y = y;
        cmd_ptr->z = z;
        cmd_ptr->roll = roll;
        cmd_ptr->pitch = pitch;
        cmd_ptr->yaw = yaw;

        usleep(100000); // 100ms delay
    }

    munmap(cmd_ptr, DRONE_CMD_SIZE);
    close(fd);

    return 0;
}