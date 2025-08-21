//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define PORT 12345
#define BAUDRATE B115200
#define TIMEOUT 1000

#define MOVE_UP 'A'
#define MOVE_DOWN 'B'
#define MOVE_LEFT 'C'
#define MOVE_RIGHT 'D'
#define TAKE_OFF 'E'
#define LAND 'F'
#define STOP 'G'

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[1024];
    int n;
    FILE *fp;
    char ch;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    fprintf(stdout, "Connected to server.\n");

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        n = read(sock, buffer, sizeof(buffer));
        if (n <= 0) {
            if (n == 0)
                fprintf(stdout, "Server disconnected.\n");
            else
                perror("read");
            break;
        }

        fprintf(stdout, "Received from server: %s", buffer);

        if (strncmp(buffer, "TAKE_OFF", 8) == 0) {
            fprintf(stdout, "Drone took off.\n");
        } else if (strncmp(buffer, "LAND", 4) == 0) {
            fprintf(stdout, "Drone landed.\n");
        } else if (strncmp(buffer, "STOP", 4) == 0) {
            fprintf(stdout, "Drone stopped.\n");
        }
    }

    close(sock);

    return 0;
}