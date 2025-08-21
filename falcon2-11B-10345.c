//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/tcp.h>

int main() {
    struct sockaddr_in serv_addr;
    int sockfd;
    int port;
    char buffer[1024];
    int i;
    int j;
    int status;
    int bytes_read;
    struct timeval timeout;
    struct sockaddr_in client_addr;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error: Creating socket");
        exit(EXIT_FAILURE);
    }

    timeout.tv_sec = 5;
    timeout.tv_usec = 0;

    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1234);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error: Binding to socket");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);

    for (;;) {
        printf("Waiting for connections\n");
        client_addr.sin_family = AF_INET;
        socklen_t client_addr_size = sizeof(client_addr);
        socklen_t server_addr_size = sizeof(server_addr);
        status = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_size);
        if (status < 0) {
            perror("Error: Accepting connections");
            exit(EXIT_FAILURE);
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        server_addr.sin_port = htons(1234);

        status = connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr));
        if (status < 0) {
            perror("Error: Connecting to server");
            exit(EXIT_FAILURE);
        }

        for (i = 0; i < 10; i++) {
            bytes_read = read(sockfd, buffer, sizeof(buffer));
            if (bytes_read < 0) {
                perror("Error: Reading from socket");
                exit(EXIT_FAILURE);
            }

            if (strcmp(buffer, "Hello from server") == 0) {
                printf("Received Hello from server\n");
                break;
            }
        }

        for (j = 0; j < 10; j++) {
            bytes_read = write(sockfd, "Hello from client", sizeof("Hello from client"));
            if (bytes_read < 0) {
                perror("Error: Writing to socket");
                exit(EXIT_FAILURE);
            }
        }

        printf("Closing connection\n");
        close(sockfd);
        break;
    }

    return 0;
}