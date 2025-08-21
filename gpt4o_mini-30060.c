//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void connect_to_email_server(int sockfd, const char *server) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    // Convert IPv4 address from text to binary
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection Failed");
    }
}

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char buffer[BUFFER_SIZE] = {0};
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);
}

void login(int sockfd, const char *username, const char *password) {
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "USER %s\r\n", username);
    send_command(sockfd, cmd);
    snprintf(cmd, sizeof(cmd), "PASS %s\r\n", password);
    send_command(sockfd, cmd);
}

void list_emails(int sockfd) {
    send_command(sockfd, "LIST\r\n");
}

void retrieve_email(int sockfd, int email_number) {
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "RETR %d\r\n", email_number);
    send_command(sockfd, cmd);
}

void quit(int sockfd) {
    send_command(sockfd, "QUIT\r\n");
}

int main() {
    int sockfd;
    const char *server = "pop.your-email-provider.com"; // Replace with actual email provider
    const char *username = "your-email@example.com"; // Replace with your email
    const char *password = "your-password"; // Replace with your password

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Socket creation error");
    }

    connect_to_email_server(sockfd, server);
    
    send_command(sockfd, "CONNECT\r\n");
    
    login(sockfd, username, password);
    
    list_emails(sockfd);
    
    int email_number = 1; // For demonstration, retrieving first email
    retrieve_email(sockfd, email_number);
    
    quit(sockfd);
    
    close(sockfd);
    return 0;
}