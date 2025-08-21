//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>

// Global variables
int sockfd;
struct sockaddr_in servaddr;

// Function to handle SIGINT signal
void signal_handler(int sig) {
    printf("\nExiting...\n");
    close(sockfd);
    exit(0);
}

int main() {
    // Register signal handler
    signal(SIGINT, signal_handler);

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set up server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Read and write data to the server
    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        printf("Enter a message to send to the server: ");
        fgets(buffer, sizeof(buffer), stdin);

        // Check for suspicious activity
        if (strstr(buffer, "DROP") || strstr(buffer, "DELETE") || strstr(buffer, "UPDATE")) {
            printf("Suspicious activity detected! Aborting...\n");
            close(sockfd);
            exit(1);
        }

        // Send the message to the server
        if (write(sockfd, buffer, strlen(buffer)) < 0) {
            perror("write");
            exit(1);
        }

        // Read the response from the server
        memset(buffer, 0, sizeof(buffer));
        if (read(sockfd, buffer, sizeof(buffer)) < 0) {
            perror("read");
            exit(1);
        }

        // Print the response
        printf("Response from the server: %s\n", buffer);
    }

    // Close the socket
    close(sockfd);

    return 0;
}