//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <pthread.h>
#include <signal.h>

#define SERIAL_PORT "/dev/ttyUSB0"
#define BAUD_RATE B115200
#define BUFFER_SIZE 256

typedef struct {
    char command[BUFFER_SIZE];
    int command_length;
} drone_command;

volatile sig_atomic_t keep_running = 1;

void intHandler(int dummy) {
    keep_running = 0;
}

void *communication_thread(void *arg) {
    int fd = *(int *)arg;
    char buffer[BUFFER_SIZE];

    while (keep_running) {
        int bytes_read = read(fd, buffer, sizeof(buffer) - 1);
        if (bytes_read > 0) {
            buffer[bytes_read] = '\0';
            printf("Received: %s\n", buffer);
        }
        usleep(100000);  // Sleep for 100ms
    }
    return NULL;
}

int setup_serial_port(int *fd) {
    struct termios options;

    *fd = open(SERIAL_PORT, O_RDWR | O_NOCTTY | O_NDELAY);
    if (*fd == -1) {
        perror("Opening serial port");
        return -1;
    }

    fcntl(*fd, F_SETFL, 0);

    tcgetattr(*fd, &options);
    cfsetispeed(&options, BAUD_RATE);
    cfsetospeed(&options, BAUD_RATE);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    
    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    options.c_oflag &= ~OPOST;

    options.c_cc[VTIME] = 0;
    options.c_cc[VMIN] = 1;

    tcsetattr(*fd, TCSANOW, &options);
    return 0;
}

void send_command(int fd, drone_command *drone_cmd) {
    write(fd, drone_cmd->command, drone_cmd->command_length);
    printf("Sent: %s\n", drone_cmd->command);
}

int main() {
    signal(SIGINT, intHandler);
    int serial_fd;
    
    if (setup_serial_port(&serial_fd) < 0) {
        return EXIT_FAILURE;
    }

    pthread_t comm_thread;
    if (pthread_create(&comm_thread, NULL, communication_thread, &serial_fd)) {
        perror("Failed to create thread");
        close(serial_fd);
        return EXIT_FAILURE;
    }

    drone_command cmd;
    while (keep_running) {
        printf("Enter command for the drone (or type 'exit' to quit): ");
        fgets(cmd.command, sizeof(cmd.command), stdin);
        cmd.command_length = strlen(cmd.command);

        if (strncmp(cmd.command, "exit", 4) == 0) {
            break;
        }

        send_command(serial_fd, &cmd);
    }

    keep_running = 0;
    pthread_join(comm_thread, NULL);
    close(serial_fd);
    printf("Drone control terminated.\n");
    return EXIT_SUCCESS;
}