//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <time.h>

// Global variables
int sockfd;
struct sockaddr_in servaddr;

// Function prototypes
void sigalrm_handler(int signum);
void send_ping(void);
void receive_pong(void);

// Main function
int main(int argc, char *argv[])
{
    // Check usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    if (inet_aton(argv[1], &servaddr.sin_addr) == 0) {
        fprintf(stderr, "Invalid IP address: %s\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    // Set up the signal handler for SIGALRM
    signal(SIGALRM, sigalrm_handler);

    // Send a ping
    send_ping();

    // Receive a pong
    receive_pong();

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}

// Function to handle the SIGALRM signal
void sigalrm_handler(int signum)
{
    // Print a message
    printf("No response from server. Is it taking a siesta?\n");

    // Exit the program
    exit(EXIT_FAILURE);
}

// Function to send a ping
void send_ping(void)
{
    // Set up the timeout
    alarm(2);

    // Send the ping
    sendto(sockfd, "ping", 4, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
}

// Function to receive a pong
void receive_pong(void)
{
    // Set up the buffer
    char buffer[1024];

    // Receive the pong
    int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
    if (n == -1) {
        perror("recvfrom");
        exit(EXIT_FAILURE);
    }

    // Print the pong
    printf("Received pong: %s\n", buffer);

    // Cancel the timeout
    alarm(0);
}