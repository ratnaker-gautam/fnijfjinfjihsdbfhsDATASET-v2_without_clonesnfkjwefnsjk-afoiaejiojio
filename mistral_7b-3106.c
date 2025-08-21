//MISTRAL-7B DATASET v1.0 Category: Smart home automation ; Style: recursive
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x27 // I2C address of the light controller

typedef struct {
    int fd;
    char name[20];
} i2c_device_t;

i2c_device_t light;

void control_light(int state) {
    char cmd[3];

    if (state) {
        cmd[0] = 0x01;
    } else {
        cmd[0] = 0x00;
    }

    if (ioctl(light.fd, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to select device");
        return;
    }

    if (write(light.fd, cmd, sizeof(cmd)) != sizeof(cmd)) {
        perror("Failed to write to device");
        return;
    }

    printf("%s: Light %s\n", __func__, state ? "turned on" : "turned off");
}

void turn_on_all_lights(int num_lights) {
    if (num_lights > 0) {
        control_light(1);
        turn_on_all_lights(num_lights - 1);
    }
}

void turn_off_all_lights(int num_lights) {
    if (num_lights > 0) {
        control_light(0);
        turn_off_all_lights(num_lights - 1);
    }
}

int main(int argc, char **argv) {
    int num_lights = 5; // Number of lights in the smart home

    if ((light.fd = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open I2C bus");
        return 1;
    }

    strcpy(light.name, "/dev/i2c-1");

    printf("Initializing %d lights...\n", num_lights);

    turn_on_all_lights(num_lights);
    sleep(2);
    turn_off_all_lights(num_lights);

    printf("All lights turned on and off successfully.\n");

    close(light.fd);

    return 0;
}