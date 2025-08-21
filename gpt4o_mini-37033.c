//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define DRONE_PORT "/dev/ttyUSB0"
#define CMD_TAKEOFF "TAKEOFF\n"
#define CMD_LAND "LAND\n"
#define CMD_MOVE_UP "MOVE UP\n"
#define CMD_MOVE_DOWN "MOVE DOWN\n"
#define CMD_MOVE_LEFT "MOVE LEFT\n"
#define CMD_MOVE_RIGHT "MOVE RIGHT\n"
#define CMD_HOVER "HOVER\n"

int serial_init(const char *port);
void send_command(int fd, const char *cmd);
void set_terminal_mode();
char getch();

int main() {
    int drone_fd;
    char command;

    drone_fd = serial_init(DRONE_PORT);
    if (drone_fd == -1) {
        perror("Failed to open drone port");
        return EXIT_FAILURE;
    }

    set_terminal_mode();

    printf("Drone Remote Control:\n");
    printf("w - Move Up\n");
    printf("s - Move Down\n");
    printf("a - Move Left\n");
    printf("d - Move Right\n");
    printf("t - Takeoff\n");
    printf("l - Land\n");
    printf("h - Hover\n");
    printf("q - Quit\n");

    while (1) {
        command = getch();
        switch (command) {
            case 'w':
                send_command(drone_fd, CMD_MOVE_UP);
                break;
            case 's':
                send_command(drone_fd, CMD_MOVE_DOWN);
                break;
            case 'a':
                send_command(drone_fd, CMD_MOVE_LEFT);
                break;
            case 'd':
                send_command(drone_fd, CMD_MOVE_RIGHT);
                break;
            case 't':
                send_command(drone_fd, CMD_TAKEOFF);
                break;
            case 'l':
                send_command(drone_fd, CMD_LAND);
                break;
            case 'h':
                send_command(drone_fd, CMD_HOVER);
                break;
            case 'q':
                printf("Quitting...\n");
                close(drone_fd);
                return EXIT_SUCCESS;
            default:
                printf("Invalid command\n");
                break;
        }
    }

    close(drone_fd);
    return EXIT_SUCCESS;
}

int serial_init(const char *port) {
    int fd = open(port, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        return -1;
    }

    struct termios options;
    tcgetattr(fd, &options);
    options.c_cflag = B9600 | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &options);
    
    return fd;
}

void send_command(int fd, const char *cmd) {
    write(fd, cmd, strlen(cmd));
}

void set_terminal_mode() {
    struct termios tty;
    tcgetattr(STDIN_FILENO, &tty);
    tty.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &tty);
}

char getch() {
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0)
        perror ("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    old.c_cc[VMIN] = 1;
    old.c_cc[VTIME] = 0;
    if (tcsetattr(0, TCSANOW, &old) < 0)
        perror ("tcsetattr()");
    if (read(0, &buf, 1) < 0)
        perror ("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    tcsetattr(0, TCSADRAIN, &old);
    return (buf);
}