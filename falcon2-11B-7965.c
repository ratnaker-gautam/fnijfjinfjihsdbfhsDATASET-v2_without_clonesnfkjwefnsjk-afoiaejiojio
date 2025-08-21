//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 8080

int main()
{
    int sockfd, new_fd;
    struct sockaddr_in servaddr;
    char buffer[1024];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Fill in server address structure
    memset((char*)&servaddr, '\0', sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind socket to local address
    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 3);

    while(1) {
        // Accept incoming connection
        new_fd = accept(sockfd, (struct sockaddr*)NULL, NULL);
        if (new_fd < 0) {
            perror("Error accepting connection");
            exit(EXIT_FAILURE);
        }

        // Read data from client
        bzero(buffer, sizeof(buffer));
        read(new_fd, buffer, sizeof(buffer));

        // Process data
        printf("Received data: %s\n", buffer);

        // Send reply back to client
        sprintf(buffer, "Hello from server!");
        write(new_fd, buffer, strlen(buffer));

        // Close client connection
        close(new_fd);
    }

    close(sockfd);
    return 0;
}