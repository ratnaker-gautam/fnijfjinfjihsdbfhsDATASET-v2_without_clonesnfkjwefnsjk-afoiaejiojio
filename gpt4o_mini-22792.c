//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXLINE 1024
#define SERVER_PORT 110

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void pop3_connect(int sockfd) {
    char buffer[MAXLINE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
}

int pop3_login(int sockfd, const char *user, const char *pass) {
    char cmd[MAXLINE];
    snprintf(cmd, sizeof(cmd), "USER %s\r\n", user);
    send(sockfd, cmd, strlen(cmd), 0);
    
    char buffer[MAXLINE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
    
    snprintf(cmd, sizeof(cmd), "PASS %s\r\n", pass);
    send(sockfd, cmd, strlen(cmd), 0);
    
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
    
    return strncmp(buffer, "+OK", 3) == 0;
}

void pop3_list(int sockfd) {
    char cmd[MAXLINE] = "LIST\r\n";
    send(sockfd, cmd, strlen(cmd), 0);
    
    char buffer[MAXLINE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer); // Server confirmation
    
    while (recv(sockfd, buffer, sizeof(buffer), 0) > 0 && strncmp(buffer, ".\r\n", 3) != 0) {
        printf("Email: %s", buffer);
    }
}

void pop3_retrieve(int sockfd, const char *msg_num) {
    char cmd[MAXLINE];
    snprintf(cmd, sizeof(cmd), "RETR %s\r\n", msg_num);
    send(sockfd, cmd, strlen(cmd), 0);
    
    char buffer[MAXLINE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
    
    while (recv(sockfd, buffer, sizeof(buffer), 0) > 0 && strncmp(buffer, ".\r\n", 3) != 0) {
        printf("%s", buffer);
    }
}

void pop3_disconnect(int sockfd) {
    send(sockfd, "QUIT\r\n", 7, 0);
    char buffer[MAXLINE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    const char *server_ip = "127.0.0.1"; // Replace with your POP3 server
    const char *user = "your_username";  // Replace with your username
    const char *pass = "your_password";   // Replace with your password

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        error_handling("Socket creation error");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(server_ip);
    server_addr.sin_port = htons(SERVER_PORT);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error_handling("Connection failed");

    // Start POP3 protocol
    pop3_connect(sockfd);
    
    // Login
    if (!pop3_login(sockfd, user, pass)) {
        printf("Login failed!\n");
        close(sockfd);
        return 1;
    }

    // List Emails
    printf("\nListing Emails:\n");
    pop3_list(sockfd);

    // Retrieve a specific email (e.g., the first one)
    printf("\nRetrieving Email:\n");
    pop3_retrieve(sockfd, "1");

    // Disconnect
    pop3_disconnect(sockfd);
    
    close(sockfd);
    return 0;
}