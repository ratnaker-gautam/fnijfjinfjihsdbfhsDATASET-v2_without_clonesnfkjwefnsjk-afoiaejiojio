//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <string.h>

#define KEYCODE_UP 65
#define KEYCODE_DOWN 66
#define KEYCODE_LEFT 68
#define KEYCODE_RIGHT 67
#define KEYCODE_SPACE 32
#define KEYCODE_Q 113

int fd;
struct termios oldterm, newterm;

void init_keyboard() {
    tcgetattr(fd, &oldterm);
    newterm = oldterm;
    newterm.c_lflag &= ~ICANON;
    newterm.c_lflag &= ~ECHO;
    newterm.c_cc[VMIN] = 1;
    newterm.c_cc[VTIME] = 0;
    tcsetattr(fd, TCSANOW, &newterm);
}

void restore_keyboard() {
    tcsetattr(fd, TCSANOW, &oldterm);
}

void signal_handler(int signum) {
    restore_keyboard();
    exit(0);
}

int main() {
    // Open the keyboard device
    fd = open("/dev/tty", O_RDWR);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Initialize the keyboard
    init_keyboard();

    // Set up the signal handler
    signal(SIGINT, signal_handler);

    // Main loop
    while (1) {
        // Read a keycode from the keyboard
        unsigned char keycode;
        read(fd, &keycode, 1);

        // Handle the keycode
        switch (keycode) {
            case KEYCODE_UP:
                printf("Up\n");
                break;
            case KEYCODE_DOWN:
                printf("Down\n");
                break;
            case KEYCODE_LEFT:
                printf("Left\n");
                break;
            case KEYCODE_RIGHT:
                printf("Right\n");
                break;
            case KEYCODE_SPACE:
                printf("Space\n");
                break;
            case KEYCODE_Q:
                printf("Quit\n");
                restore_keyboard();
                exit(0);
                break;
            default:
                printf("Unknown keycode: %d\n", keycode);
                break;
        }
    }

    return EXIT_SUCCESS;
}