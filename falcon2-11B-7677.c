//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_CLIENTS 5

int listen_tcp(int port) {
    int sockfd, new_socket;
    struct sockaddr_in server;
    int opt = 1;
    struct timeval timeout;
    char buffer[1024];
    struct hostent *server_host;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error in socket creation");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = INADDR_ANY;

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int));
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(int));

    if (bind(sockfd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("Error in binding");
        return 1;
    }

    listen(sockfd, MAX_CLIENTS);

    timeout.tv_sec = 5;
    timeout.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        perror("Error in setting timeout");
        return 1;
    }

    while (1) {
        new_socket = accept(sockfd, (struct sockaddr*)NULL, NULL);
        if (new_socket < 0) {
            perror("Error in accept");
            continue;
        }

        read(new_socket, buffer, sizeof(buffer));
        write(new_socket, "ACK", sizeof("ACK") - 1);
        close(new_socket);
    }
}

int main() {
    listen_tcp(8080);
    return 0;
}