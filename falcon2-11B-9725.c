//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 1234
#define MAX_CLIENTS 5

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_fd, new_socket, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        error("Failed to create socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Failed to bind socket");
    }

    listen(server_fd, MAX_CLIENTS);

    while (1) {
        conn_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_size);
        if (conn_fd < 0) {
            error("Failed to accept connection");
        }

        printf("Connected by client %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        pid_t child_pid = fork();
        if (child_pid < 0) {
            error("Failed to fork child process");
        } else if (child_pid == 0) {
            // Child process
            close(conn_fd);
            exit(0);
        } else {
            // Parent process
            close(conn_fd);
            break;
        }
    }

    return 0;
}