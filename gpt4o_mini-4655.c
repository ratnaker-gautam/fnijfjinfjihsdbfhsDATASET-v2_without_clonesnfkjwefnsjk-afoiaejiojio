//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Function to create and return a UDP socket
int create_socket() {
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        error("Socket creation failed");
    }
    return sockfd;
}

// Function to set up the address structure
void setup_address(struct sockaddr_in *addr, const char *ip_address) {
    memset(addr, 0, sizeof(*addr));
    addr->sin_family = AF_INET;
    addr->sin_port = htons(PORT);
    if (inet_pton(AF_INET, ip_address, &addr->sin_addr) <= 0) {
        error("Invalid address or Address not supported");
    }
}

// Function to send messages
void send_message(int sockfd, struct sockaddr_in *addr) {
    char message[BUFFER_SIZE];
    while (1) {
        printf("Enter message: ");
        fgets(message, BUFFER_SIZE, stdin);

        if (sendto(sockfd, message, strlen(message), MSG_CONFIRM, 
                   (const struct sockaddr *)addr, sizeof(*addr)) < 0) {
            error("Message send failed");
        }

        if (strncmp(message, "exit", 4) == 0) {
            break;
        }
    }
}

// Function to receive messages
void receive_message(int sockfd) {
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        
        int n = recvfrom(sockfd, buffer, BUFFER_SIZE, MSG_WAITALL, 
                         (struct sockaddr *)&addr, &addr_len);
        if (n < 0) {
            error("Message receive failed");
        }

        printf("Received: %s", buffer);
        
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Chat ended by other party.\n");
            break;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int sockfd = create_socket();

    struct sockaddr_in addr;
    setup_address(&addr, argv[1]);

    // Fork to create a child process for sending and receiving
    if (fork() == 0) {
        // Child process
        printf("Child process: Type 'exit' to quit.\n");
        send_message(sockfd, &addr);
    } else {
        // Parent process
        printf("Parent process: Listening for incoming messages.\n");
        receive_message(sockfd);
    }

    close(sockfd);
    return 0;
}