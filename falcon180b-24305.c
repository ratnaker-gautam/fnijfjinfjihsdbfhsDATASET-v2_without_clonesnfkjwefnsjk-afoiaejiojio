//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUD_RATE B9600
#define DEVICE_NAME "/dev/ttyUSB0"

unsigned char data_buffer[1024];
unsigned int data_buffer_index = 0;

void init_serial_port(int fd) {
    struct termios options;
    memset(&options, 0, sizeof(options));
    tcgetattr(fd, &options);
    cfsetispeed(&options, BAUD_RATE);
    cfsetospeed(&options, BAUD_RATE);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;
    options.c_iflag |= (INPCK | ISTRIP);
    options.c_oflag = 0;
    tcsetattr(fd, TCSANOW, &options);
}

int send_command(int fd, const char* command) {
    int len = strlen(command);
    int ret = write(fd, command, len);
    if (ret!= len) {
        printf("Error: Failed to send command\n");
        return -1;
    }
    return 0;
}

int receive_data(int fd, unsigned char* buffer, int max_size) {
    int ret = read(fd, buffer, max_size);
    if (ret <= 0) {
        printf("Error: Failed to receive data\n");
        return -1;
    }
    return ret;
}

void process_data(unsigned char* buffer, int size) {
    for (int i = 0; i < size; i++) {
        if (data_buffer_index >= sizeof(data_buffer)) {
            printf("Error: Data buffer overflow\n");
            return;
        }
        data_buffer[data_buffer_index++] = buffer[i];
    }
}

void drone_control() {
    int fd = open(DEVICE_NAME, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd < 0) {
        printf("Error: Failed to open serial port\n");
        exit(1);
    }
    init_serial_port(fd);

    while (1) {
        char input[1024];
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);
        send_command(fd, input);

        unsigned char buffer[1024];
        int ret = receive_data(fd, buffer, sizeof(buffer));
        if (ret > 0) {
            process_data(buffer, ret);
        }
    }

    close(fd);
}

int main() {
    drone_control();
    return 0;
}