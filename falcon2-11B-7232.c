//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int sockfd, portno, newsockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[100];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    // Initialize the server address structure
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1234);

    // Bind the socket to the specified address and port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &addrlen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(1);
        }

        // Print the IP address of the client
        printf("Connected to: %s\n", inet_ntoa(cli_addr.sin_addr));

        while (1) {
            bzero(buf, 100);

            // Read data from the client
            read(newsockfd, buf, 100);

            // Check if the client wants to quit
            if (strncmp(buf, "quit", 4) == 0)
                break;

            // Send data back to the client
            write(newsockfd, buf, strlen(buf));
        }

        // Close the client socket
        close(newsockfd);
    }

    // Close the server socket
    close(sockfd);
    return 0;
}