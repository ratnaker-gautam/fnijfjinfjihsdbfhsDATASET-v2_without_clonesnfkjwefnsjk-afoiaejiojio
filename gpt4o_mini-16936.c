//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_BUFFER 1024
#define SERVER_PORT 110
#define POP3_TIMEOUT 5

// Function prototypes
void error(const char *msg);
void pop3_receive(int sockfd);
void pop3_authenticate(int sockfd, const char *user, const char *pass);
void pop3_retrieve_message(int sockfd, int msg_num);

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    const char *server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Unable to create socket");
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    
    // Resolve server IP
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        error("Invalid address or address not supported");
    }

    // Connect to the POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Read server greeting
    pop3_receive(sockfd);
    
    // Authenticate the user
    pop3_authenticate(sockfd, username, password);
    
    // Retrieve message statistics
    pop3_receive(sockfd);
    
    // Retrieve a specific message (for demonstration, we retrieve the first one)
    pop3_retrieve_message(sockfd, 1);
    
    // Cleanup and exit
    close(sockfd);
    return 0;
}

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void pop3_receive(int sockfd) {
    char buffer[MAX_BUFFER];
    memset(buffer, 0, MAX_BUFFER);
    
    // Set socket receive timeout
    struct timeval tv;
    tv.tv_sec = POP3_TIMEOUT;
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv);

    if (recv(sockfd, buffer, sizeof(buffer) - 1, 0) < 0) {
        error("Failed to receive data from server");
    }
    
    printf("Server: %s", buffer);
}

void pop3_authenticate(int sockfd, const char *user, const char *pass) {
    char command[MAX_BUFFER];
    
    // Send USER command
    snprintf(command, sizeof(command), "USER %s\r\n", user);
    send(sockfd, command, strlen(command), 0);
    pop3_receive(sockfd);

    // Send PASS command
    snprintf(command, sizeof(command), "PASS %s\r\n", pass);
    send(sockfd, command, strlen(command), 0);
    pop3_receive(sockfd);
}

void pop3_retrieve_message(int sockfd, int msg_num) {
    char command[MAX_BUFFER];
    
    // Send RETR command
    snprintf(command, sizeof(command), "RETR %d\r\n", msg_num);
    send(sockfd, command, strlen(command), 0);
    pop3_receive(sockfd);
}