//Falcon2-11B DATASET v1.0 Category: Networking ; Style: calm
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

// Function to create a socket
int create_socket(int domain, int type, int protocol) {
    int sockfd;
    if ((sockfd = socket(domain, type, protocol)) == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to send a message
int send_message(int sockfd, char* message, int length) {
    if (send(sockfd, message, length, 0) == -1) {
        perror("Error sending message");
        exit(EXIT_FAILURE);
    }
    return 0;
}

// Function to receive a message
int receive_message(int sockfd, char* message, int length) {
    if (recv(sockfd, message, length, 0) == -1) {
        perror("Error receiving message");
        exit(EXIT_FAILURE);
    }
    return 0;
}

int main() {
    int sockfd, portno, newsockfd, valread;
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket
    if ((sockfd = create_socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Create a server socket
    if ((portno = 12345) < 0) {
        perror("Error getting port number");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding to port");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("Error listening");
        exit(EXIT_FAILURE);
    }

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &valread);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            exit(EXIT_FAILURE);
        }

        char buffer[256];
        while (1) {
            valread = recv(newsockfd, buffer, 256, 0);
            if (valread <= 0) {
                break;
            }
            printf("Received: %s\n", buffer);
            send_message(newsockfd, "Hello from server", strlen("Hello from server"));
            close(newsockfd);
        }
        close(sockfd);
        break;
    }

    return 0;
}