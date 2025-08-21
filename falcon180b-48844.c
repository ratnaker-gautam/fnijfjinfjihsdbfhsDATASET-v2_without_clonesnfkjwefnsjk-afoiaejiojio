//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int n;
    int opt = 1;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    // set options on the socket
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // server address structure initialization
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // bind to a port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Bind failed\n");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        printf("Listen failed\n");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        // accept a connection
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        if (newsockfd < 0) {
            printf("Accept failed\n");
            exit(1);
        }

        printf("Connection accepted\n");

        // receive data from client
        while (1) {
            bzero(buffer, BUFFER_SIZE);
            n = recv(newsockfd, buffer, BUFFER_SIZE, 0);
            if (n <= 0) {
                printf("Disconnected\n");
                break;
            }

            printf("Received data: %s\n", buffer);

            // send data to client
            if (send(newsockfd, buffer, strlen(buffer), 0) < 0) {
                printf("Send failed\n");
                exit(1);
            }
        }

        // close connection
        close(newsockfd);
    }

    return 0;
}