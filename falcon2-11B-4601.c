//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <signal.h>

#define PORT 8080
#define MAX_MESSAGE_LENGTH 1000
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 5

int main(int argc, char *argv[]) {
    int server_fd, new_socket, conn_fd, n;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[BUFFER_SIZE];
    struct timeval tv;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    memset((char *) &server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    listen(server_fd, MAX_CONNECTIONS);

    while (1) {
        tv.tv_sec = 0;
        tv.tv_usec = 500000;
        setsockopt(server_fd, SOL_SOCKET, SO_RCVTIMEO, (char *) &tv, sizeof(tv));

        conn_fd = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &addrlen);
        if (conn_fd < 0) {
            perror("ERROR on accept");
            exit(EXIT_FAILURE);
        }

        signal(SIGPIPE, SIG_IGN);

        printf("Connection from %s:%d established\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        fflush(stdout);

        while ((n = recv(conn_fd, buffer, BUFFER_SIZE, 0)) > 0) {
            if (strcmp(buffer, "OFF") == 0) {
                send(conn_fd, "Light turned off\n", strlen("Light turned off\n"), 0);
                close(conn_fd);
            } else if (strcmp(buffer, "ON") == 0) {
                send(conn_fd, "Light turned on\n", strlen("Light turned on\n"), 0);
                close(conn_fd);
            } else if (strcmp(buffer, "STATUS") == 0) {
                send(conn_fd, "Light status: ON\n", strlen("Light status: ON\n"), 0);
                close(conn_fd);
            } else {
                send(conn_fd, "Invalid command\n", strlen("Invalid command\n"), 0);
                close(conn_fd);
            }
        }

        close(conn_fd);
    }

    return 0;
}