//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: multivariable
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Fill server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind socket to port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        // Accept a connection
        sockfd = accept(sockfd, NULL, NULL);
        if (sockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection from client: %s\n", inet_ntoa(serv_addr.sin_addr));

        while ((n = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
            printf("Received: %s\n", buffer);
            send(sockfd, "Thank you for connecting!", strlen("Thank you for connecting!"), 0);
        }

        close(sockfd);
        printf("Client disconnected\n");
    }

    close(sockfd);
    return 0;
}