//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    // Creating socket
    int sockfd, n;
    struct sockaddr_in serv_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(1);
    }
    // Assigning server address and port
    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);
    // Binding socket to server address and port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }
    // Listening on socket
    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(1);
    }
    printf("Server started, listening for connections on port 8080\n");
    struct sockaddr_in client_addr;
    socklen_t clientlen = sizeof(client_addr);
    while (1) {
        n = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
        if (n < 0) {
            perror("accept");
            exit(1);
        }
        printf("Accepted connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        char buffer[1024];
        while (1) {
            bzero(buffer, 1024);
            n = read(n, buffer, 1024);
            if (n < 0) {
                perror("read");
                exit(1);
            }
            buffer[n] = '\0';
            if (strncmp("bye", buffer, 3) == 0) {
                break;
            }
            send(n, buffer, strlen(buffer), 0);
        }
        close(n);
    }
    close(sockfd);
    return 0;
}