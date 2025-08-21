//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <fcntl.h>

#define KEY_UP "w"
#define KEY_DOWN "s"
#define KEY_LEFT "a"
#define KEY_RIGHT "d"
#define KEY_QUIT "q"
#define KEY_TAKEOFF "t"
#define KEY_LAND "l"
#define KEY_FLIP_FORWARD "f"
#define KEY_FLIP_BACKWARD "b"
#define KEY_FLIP_LEFT "j"
#define KEY_FLIP_RIGHT "k"

#define DRONE_PORT "/dev/ttyACM0"
#define DRONE_BAUD_RATE 9600

int drone_fd;
struct termios initial_tty_state;

void cleanup() {
    tcsetattr(STDIN_FILENO, TCSANOW, &initial_tty_state);
    close(drone_fd);
}

int init_drone() {
    drone_fd = open(DRONE_PORT, O_RDWR | O_NOCTTY);
    if (drone_fd < 0) {
        perror("open");
        return -1;
    }

    tcgetattr(STDIN_FILENO, &initial_tty_state);
    struct termios tty_state;
    tcgetattr(STDIN_FILENO, &tty_state);
    tty_state.c_lflag &= ~(ECHO | ICANON);
    tty_state.c_cc[VMIN] = 1;
    tty_state.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &tty_state);

    cfsetspeed(&tty_state, DRONE_BAUD_RATE);
    tty_state.c_cflag &= ~PARENB;
    tty_state.c_cflag &= ~CSTOPB;
    tty_state.c_cflag &= ~CSIZE;
    tty_state.c_cflag |= CS8;
    tcsetattr(drone_fd, TCSANOW, &tty_state);

    return 0;
}

void send_command(char* command) {
    write(drone_fd, command, strlen(command));
    usleep(100000);
}

void handle_input(char key) {
    switch (key) {
        case 'w':
            send_command("forward");
            break;
        case 's':
            send_command("backward");
            break;
        case 'a':
            send_command("left");
            break;
        case 'd':
            send_command("right");
            break;
        case 'q':
            send_command("land");
            exit(0);
            break;
        case 't':
            send_command("takeoff");
            break;
        case 'f':
            send_command("flip forward");
            break;
        case 'b':
            send_command("flip backward");
            break;
        case 'j':
            send_command("flip left");
            break;
        case 'k':
            send_command("flip right");
            break;
        default:
            break;
    }
}

int main() {
    if (init_drone() < 0) {
        return -1;
    }

    signal(SIGINT, cleanup);

    printf("Press 'w' to go forward, 's' to go backward, 'a' to go left, 'd' to go right, 'q' to quit, 't' to takeoff, 'l' to land, 'f' to flip forward, 'b' to flip backward, 'j' to flip left, 'k' to flip right.\n");

    char key;
    while (1) {
        key = getchar();
        handle_input(key);
    }

    return 0;
}