//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAX_PORTS 65535
#define BUFFER_SIZE 1024

int main() {
    int sockfd, portno, i;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char ip_address[INET_ADDRSTRLEN];

    // Initialize socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Set up the address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to an address and port
    bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("\nPORT SCANNER 3000:\n");
    printf("---------------------\n");
    printf("Scanning IP: %s\n", inet_ntop(AF_INET, &server_addr.sin_addr, ip_address, INET_ADDRSTRLEN));

    // Begin scanning
    for (portno = 1; portno <= MAX_PORTS; portno++) {
        server_addr.sin_port = htons(portno);

        // Connect to the server
        if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
            continue;
        }

        // Send a message to the server
        send(sockfd, "PORT SCANNER 3000!\n", 21, 0);

        // Read the response from the server
        memset(buffer, 0, BUFFER_SIZE);
        recv(sockfd, buffer, BUFFER_SIZE, 0);

        // Check if the server responded
        if (strstr(buffer, "PORT SCANNER 3000!") != NULL) {
            printf("Port %d open\n", portno);
        } else {
            printf("Port %d closed\n", portno);
        }

        close(sockfd); // Close the connection
    }

    return 0;
}