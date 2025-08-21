//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <fcntl.h>

#define KEYBOARD_UP 'w'
#define KEYBOARD_DOWN 's'
#define KEYBOARD_LEFT 'a'
#define KEYBOARD_RIGHT 'd'
#define KEYBOARD_TAKEOFF 't'
#define KEYBOARD_LAND 'l'
#define KEYBOARD_QUIT 'q'
#define KEYBOARD_TRIGGER ' '

#define DRONE_MAX_SPEED 100

struct termios oldt;

void restore_terminal_settings(void)
{
    tcsetattr(0, TCSANOW, &oldt);
}

void disable_terminal_echo(void)
{
    struct termios newt;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &newt);
}

int kbhit(void)
{
    int c = 0;
    struct timeval tv = { 0L, 0L };
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(0, &fds);
    select(1, &fds, NULL, NULL, &tv);
    if (FD_ISSET(0, &fds))
    {
        c = getchar();
    }
    return c;
}

int main(void)
{
    int fd;
    char key;
    float speed = 0.0f;
    float angle = 0.0f;

    // Open the serial port for the drone
    fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY | O_NONBLOCK);

    if (fd == -1)
    {
        perror("open");
        return EXIT_FAILURE;
    }

    // Disable terminal echo
    disable_terminal_echo();

    // Main loop
    while (1)
    {
        // Read keyboard input
        key = kbhit();

        // Process keyboard input
        switch (key)
        {
            case KEYBOARD_UP:
                // Increase speed
                speed += 1.0f;
                break;
            case KEYBOARD_DOWN:
                // Decrease speed
                speed -= 1.0f;
                break;
            case KEYBOARD_LEFT:
                // Turn left
                angle += 1.0f;
                break;
            case KEYBOARD_RIGHT:
                // Turn right
                angle -= 1.0f;
                break;
            case KEYBOARD_TAKEOFF:
                // Take off
                write(fd, "takeoff", 6);
                break;
            case KEYBOARD_LAND:
                // Land
                write(fd, "land", 4);
                break;
            case KEYBOARD_QUIT:
                // Quit
                goto quit;
        }

        // Send control commands to the drone
        write(fd, &speed, sizeof(float));
        write(fd, &angle, sizeof(float));

        // Limit speed and angle
        speed = fmax(0.0f, fmin(speed, DRONE_MAX_SPEED));
        angle = fmod(angle, 360.0f);
    }

quit:
    // Restore terminal settings
    restore_terminal_settings();

    // Close the serial port
    close(fd);

    return EXIT_SUCCESS;
}