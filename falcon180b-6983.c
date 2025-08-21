//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_PORTS 65535
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {

    int sock = 0;
    struct sockaddr_in server;
    int port = 0;
    char *ip = "127.0.0.1";
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(server);
    int max_fd = 0;
    fd_set master_fds, read_fds;

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(ip);
    server.sin_port = htons(port);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        return 1;
    }

    FD_SET(sock, &master_fds);
    max_fd = sock;

    while (1) {
        read_fds = master_fds;
        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            printf("Error with select\n");
            return 1;
        }

        for (int i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == sock) {
                    memset(buffer, 0, BUFFER_SIZE);
                    int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
                    if (bytes_received <= 0) {
                        close(sock);
                        printf("Connection closed by server\n");
                        return 1;
                    }
                    printf("Response from server: %s", buffer);
                } else {
                    close(i);
                }
            }
        }
    }

    return 0;
}