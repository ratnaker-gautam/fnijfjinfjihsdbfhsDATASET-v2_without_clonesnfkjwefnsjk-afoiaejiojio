//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, new_socket;
    struct sockaddr_in server, client;
    char buf[1024];
    int n;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error in socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error in connecting to server");
        exit(1);
    }

    printf("Connected to server.\n");

    while (1) {
        n = recv(sockfd, buf, sizeof(buf), 0);
        if (n < 0) {
            perror("Error in recv");
            exit(1);
        }

        new_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (new_socket < 0) {
            perror("Error in socket");
            exit(1);
        }

        client.sin_family = AF_INET;
        client.sin_addr.s_addr = inet_addr("127.0.0.1");
        client.sin_port = htons(0);

        if (connect(new_socket, (struct sockaddr *)&client, sizeof(client)) < 0) {
            perror("Error in connecting to client");
            exit(1);
        }

        if (send(new_socket, buf, n, 0) < 0) {
            perror("Error in sending data to client");
            exit(1);
        }

        if (send(new_socket, "HTTP/1.1 200 OK\r\n\r\n", 26, 0) < 0) {
            perror("Error in sending response to client");
            exit(1);
        }

        close(new_socket);
    }

    return 0;
}