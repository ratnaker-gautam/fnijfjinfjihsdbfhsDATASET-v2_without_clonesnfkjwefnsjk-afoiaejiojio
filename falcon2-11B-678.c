//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <math.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];
    int n;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Reserve space in the name system for this socket
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&portno);
    if (newsockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Send a message to the client
    printf("Connected by client with address: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {
        // Read data from the client
        n = read(newsockfd, buffer, 256);
        if (n < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        buffer[n] = '\0';

        // Convert the input to integers
        int x = atoi(buffer);
        int y = atoi(buffer + 1);
        int z = atoi(buffer + 2);

        // Update the vehicle position
        float x_pos = 10 * sin(x / 1000.0);
        float y_pos = 10 * cos(y / 1000.0);
        float z_pos = 10 * sin(z / 1000.0);
        printf("Vehicle position: (%f, %f, %f)\n", x_pos, y_pos, z_pos);

        // Send the updated position back to the client
        write(newsockfd, buffer, strlen(buffer));
    }

    return 0;
}