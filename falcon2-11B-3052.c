//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sockfd, new_sockfd, portno, n;
    struct sockaddr_in serveraddr, clientaddr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    // Bind the socket to a port
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);
    printf("Listening on port 8080...\n");
    while (1) {
        // Accept a connection
        new_sockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &portno);
        if (new_sockfd < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read from the client
        n = read(new_sockfd, buffer, sizeof(buffer));
        printf("Received %d bytes from client: %s\n", n, buffer);

        // Forward the data to the server
        write(sockfd, buffer, n);

        // Close the connection
        close(new_sockfd);
    }
    return 0;
}