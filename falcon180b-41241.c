//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define TRUE 1
#define FALSE 0
#define BUF_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {

    int sockfd, new_socket;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);
    char buffer[BUF_SIZE];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        // Accept a connection
        if ((new_socket = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s on port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Fork a child process to handle the connection
        if (fork() == 0) {
            // Child process
            close(sockfd);

            while (TRUE) {
                bzero(buffer, BUF_SIZE);
                int bytes_received = recv(new_socket, buffer, BUF_SIZE, 0);

                if (bytes_received <= 0) {
                    break;
                }

                printf("Received message: %s\n", buffer);

                if (send(new_socket, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                    perror("send");
                    exit(EXIT_FAILURE);
                }
            }

            close(new_socket);
            exit(EXIT_SUCCESS);
        } else {
            // Parent process
            close(new_socket);
        }
    }

    return 0;
}