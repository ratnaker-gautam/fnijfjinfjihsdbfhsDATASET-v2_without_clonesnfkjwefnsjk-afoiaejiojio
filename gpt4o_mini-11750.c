//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <pthread.h>

#define DRONE_PORT "/dev/ttyUSB0"
#define BUFFER_SIZE 256

typedef struct {
    int drone_fd;
    char buffer[BUFFER_SIZE];
    int running;
} Drone;

void *receive_commands(void *arg) {
    Drone *drone = (Drone *)arg;
    while (drone->running) {
        int bytes_read = read(drone->drone_fd, drone->buffer, BUFFER_SIZE);
        if (bytes_read > 0) {
            printf("Received: %s\n", drone->buffer);
            memset(drone->buffer, 0, BUFFER_SIZE);  // Clear buffer
        }
    }
    return NULL;
}

int configure_serial_port(int fd) {
    struct termios options;
    tcgetattr(fd, &options);

    options.c_cflag = B9600 | CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;

    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &options);
    
    return 0;
}

void send_command(Drone *drone, const char *command) {
    if (drone->running) {
        write(drone->drone_fd, command, strlen(command));
        printf("Sent: %s\n", command);
    } else {
        fprintf(stderr, "Cannot send command. Drone is not running.\n");
    }
}

int init_drone(Drone *drone) {
    drone->drone_fd = open(DRONE_PORT, O_RDWR | O_NOCTTY);
    if (drone->drone_fd == -1) {
        perror("Unable to open drone port");
        return -1;
    }

    configure_serial_port(drone->drone_fd);
    drone->running = 1;
    return 0;
}

void clean_exit(Drone *drone) {
    drone->running = 0;
    close(drone->drone_fd);
    printf("Drone connection closed.\n");
}

void paranoid_check(const char *section) {
    // A mock function that simulates paranoia checks
    printf("Performing paranoid checks for %s...\n", section);
    sleep(1);
    printf("Checks complete for %s. Everything seems alright!\n", section);
}

int main() {
    Drone drone;
    pthread_t recv_thread;

    paranoid_check("Initialization");

    if (init_drone(&drone) == -1) {
        return EXIT_FAILURE;
    }

    paranoid_check("Drone status before starting commands");

    if (pthread_create(&recv_thread, NULL, receive_commands, (void *)&drone) != 0) {
        fprintf(stderr, "Error creating thread.\n");
        clean_exit(&drone);
        return EXIT_FAILURE;
    }

    // Optimistic loop to send commands
    char *commands[] = { "takeoff\n", "go_left\n", "go_right\n", "land\n", NULL };
    for (int i = 0; commands[i] != NULL; i++) {
        paranoid_check("Sending command");
        send_command(&drone, commands[i]);
        sleep(2); // Wait time to simulate action
    }

    // Clean url check case
    paranoid_check("Completion");

    clean_exit(&drone);
    pthread_join(recv_thread, NULL);
    return EXIT_SUCCESS;
}