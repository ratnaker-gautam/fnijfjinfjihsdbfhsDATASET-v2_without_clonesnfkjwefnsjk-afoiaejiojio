//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: protected
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    struct sockaddr_in serverAddr;
    int sockfd;
    int portNo = 8080;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the address struct
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(portNo);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Forcefully bind the socket to a specific port
    if (bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Start listening on the socket
    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections and handle them
    while (1) {
        int clientSockfd = accept(sockfd, NULL, NULL);
        if (clientSockfd < 0) {
            perror("accept");
            exit(1);
        }

        // Read data from the client and send it back
        char buffer[1024];
        read(clientSockfd, buffer, sizeof(buffer));
        write(clientSockfd, buffer, sizeof(buffer));
        close(clientSockfd);
    }

    close(sockfd);
    return 0;
}