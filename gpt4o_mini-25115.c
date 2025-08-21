//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 21

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        exit(1);
    }

    char *hostname = argv[1];
    char *username = argv[2];
    char password[BUFFER_SIZE];
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        error("ERROR invalid address");
    }

    // Connect to FTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting to server");
    }
    
    // Read server response
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);

    // Send username
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", username);
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);

    // Prompt for password
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    // Send password
    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", password);
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);

    // Send list command
    snprintf(buffer, sizeof(buffer), "LIST\r\n");
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);

    // Close connection and socket
    close(sockfd);
    return 0;
}