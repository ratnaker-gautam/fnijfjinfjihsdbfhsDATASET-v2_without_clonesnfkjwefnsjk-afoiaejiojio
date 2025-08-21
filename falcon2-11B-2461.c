//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, new_socket, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Start listening
    listen(sockfd, 5);
    printf("Waiting for connections...\n");

    while (1) {
        new_socket = accept(sockfd, (struct sockaddr *)&client_addr, (socklen_t*)&n);
        if (new_socket < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connected to %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Read data from client
        n = read(new_socket, buffer, sizeof(buffer));
        printf("Received %d bytes from client: %s\n", n, buffer);

        // Send data back to client
        send(new_socket, buffer, n, 0);
        printf("Sent %d bytes back to client\n", n);

        close(new_socket);
    }

    return 0;
}