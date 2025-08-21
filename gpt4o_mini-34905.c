//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define PORT 993  // IMAPS port
#define BUFFER_SIZE 2048

void clearBuffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}

void readLine(int sockfd, char *buffer) {
    ssize_t n = read(sockfd, buffer, MAX_LINE - 1);
    if (n > 0) {
        buffer[n] = '\0';
    }
}

void sendCommand(int sockfd, const char *command) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);
}

void connectToEmailServer(const char *hostname, const char *username, const char *password) {
    int sockfd;
    struct sockaddr_in server_addr;
    char recv_buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);
    
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    readLine(sockfd, recv_buffer);
    printf("Server: %s", recv_buffer);

    // Login
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "1 LOGIN %s %s", username, password);
    sendCommand(sockfd, command);
    readLine(sockfd, recv_buffer);
    printf("Login Response: %s", recv_buffer);

    // List mailboxes
    sendCommand(sockfd, "2 LIST \"\" \"*\"");
    readLine(sockfd, recv_buffer);
    printf("Mailbox List Response: %s", recv_buffer);

    // Fetching email headers
    sendCommand(sockfd, "3 FETCH 1 BODY[HEADER]");
    readLine(sockfd, recv_buffer);
    printf("Email Header: %s", recv_buffer);

    // Logout
    sendCommand(sockfd, "4 LOGOUT");
    readLine(sockfd, recv_buffer);
    printf("Logout Response: %s", recv_buffer);

    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <hostname> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    connectToEmailServer(hostname, username, password);
    return EXIT_SUCCESS;
}