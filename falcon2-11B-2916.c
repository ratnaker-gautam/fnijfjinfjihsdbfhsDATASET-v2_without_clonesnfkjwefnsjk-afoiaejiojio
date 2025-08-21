//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    // Step 1: Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Step 2: Set up the server address and port
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Step 3: Bind the socket to the server address and port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Step 4: Listen for incoming connections
    listen(sockfd, 5);

    // Step 5: Accept a connection from a client
    portno = 0;
    clilen = sizeof(cli_addr);
    cli_addr.sin_family = AF_INET;
    cli_addr.sin_port = htons(0);
    socklen_t optlen = sizeof(cli_addr);
    while (1) {
        if ((portno = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen)) < 0) {
            perror("ERROR on accept");
            exit(1);
        }
        printf("Connected to: %s\n", inet_ntoa(cli_addr.sin_addr));

        // Step 6: Receive data from the client
        bzero(buffer, 256);
        recv(portno, buffer, 255, 0);
        printf("Received: %s\n", buffer);

        // Step 7: Send a confirmation message to the client
        send(portno, "Confirmation received.\n", 20, 0);
        close(portno);
    }

    close(sockfd);
    return 0;
}