//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 10

int main() {

    int sockfd, port, n, i, status;
    char hostname[256];
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(6));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Define the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    inet_pton(AF_INET, hostname, &servaddr.sin_addr);

    // Send and receive ping messages
    for (i = 0; i < MAX_PINGS; i++) {
        char msg[10] = "Ping!";
        sendto(sockfd, msg, sizeof(msg), 0, (struct sockaddr *)&servaddr, sizeof(servaddr));

        char recv_msg[10];
        n = recvfrom(sockfd, recv_msg, sizeof(recv_msg), 0, (struct sockaddr *)&servaddr, NULL);

        // Print the received message
        printf("Received: %s\n", recv_msg);

        // Check if the ping was successful
        if (strcmp(recv_msg, "Pong!") == 0) {
            status = 0;
        } else {
            status = 1;
        }
    }

    // Close the socket
    close(sockfd);

    // Print the final status
    if (status == 0) {
        printf("All pings successful!\n");
    } else {
        printf("There were errors with the pings.\n");
    }

    return 0;
}