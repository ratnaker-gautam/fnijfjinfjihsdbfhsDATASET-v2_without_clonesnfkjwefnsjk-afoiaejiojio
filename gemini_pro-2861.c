//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Custom data structure to represent a message
typedef struct {
    char type;  // Message type ('D' for data, 'A' for ACK)
    int seq_num;  // Sequence number
    char data[512];  // Data payload
} message;

// Helper function to send a message
int send_message(int sockfd, message *msg) {
    return send(sockfd, msg, sizeof(message), 0);
}

// Helper function to receive a message
int receive_message(int sockfd, message *msg) {
    return recv(sockfd, msg, sizeof(message), 0);
}

// Main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Get the server's address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5432);
    if (inet_aton("127.0.0.1", &server_addr.sin_addr) == 0) {
        perror("inet_aton");
        return EXIT_FAILURE;
    }

    // Initialize the sequence number
    int seq_num = 0;

    // Main loop
    while (1) {
        // Get user input
        char input[512];
        printf("Enter a message to send: ");
        fgets(input, 512, stdin);

        // Create a message
        message msg;
        msg.type = 'D';
        msg.seq_num = seq_num;
        strcpy(msg.data, input);

        // Send the message
        if (send_message(sockfd, &msg) == -1) {
            perror("send");
            return EXIT_FAILURE;
        }

        // Wait for an ACK
        message ack;
        if (receive_message(sockfd, &ack) == -1) {
            perror("recv");
            return EXIT_FAILURE;
        }

        // Check if the ACK is valid
        if (ack.type != 'A' || ack.seq_num != seq_num) {
            printf("Invalid ACK received.\n");
            continue;
        }

        // Increment the sequence number
        seq_num++;
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}