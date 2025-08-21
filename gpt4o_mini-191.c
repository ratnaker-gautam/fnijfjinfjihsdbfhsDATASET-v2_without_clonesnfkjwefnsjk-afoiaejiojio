//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command, char *response) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);
    read(sockfd, response, BUFFER_SIZE - 1);
    printf("%s", response);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error opening socket");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, server, &serv_addr.sin_addr) <= 0) {
        error("Invalid address or address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("Connection failed");
    }

    read(sockfd, buffer, BUFFER_SIZE - 1);
    printf("%s", buffer);

    // User authentication
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sockfd, command, buffer);
    
    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sockfd, command, buffer);
  
    // Get number of messages
    send_command(sockfd, "STAT", buffer);
    int num_messages = 0;
    sscanf(buffer, "+OK %d", &num_messages);
    printf("Number of messages: %d\n", num_messages);
    
    // Retrieve and print the subjects of the messages
    for (int i = 1; i <= num_messages; i++) {
        snprintf(command, sizeof(command), "TOP %d 0", i);
        send_command(sockfd, command, buffer);
        printf("Message %d: %s\n", i, buffer);
    }

    // Logout
    send_command(sockfd, "QUIT", buffer);
    
    close(sockfd);
    return 0;
}