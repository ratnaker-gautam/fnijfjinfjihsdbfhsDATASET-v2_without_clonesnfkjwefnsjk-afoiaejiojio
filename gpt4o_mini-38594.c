//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define IMAP_PORT 143
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *command, char *response) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
}

void connect_to_imap_server(const char *host, const char *username, const char *password) {
    int sockfd;
    struct sockaddr_in server_addr;
    char response[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Could not create socket");
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // Retrieve welcome message
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
    printf("Server: %s\n", response);

    // Login
    char login_command[BUFFER_SIZE];
    snprintf(login_command, sizeof(login_command), "a001 LOGIN %s %s\r\n", username, password);
    send_command(sockfd, login_command, response);
    printf("Server: %s\n", response);

    // List Mailboxes
    send_command(sockfd, "a002 LIST \"\" \"*\"\r\n", response);
    printf("Server: %s\n", response);
    
    // Close the connection
    send_command(sockfd, "a003 LOGOUT\r\n", response);
    printf("Server: %s\n", response);

    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(1);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    connect_to_imap_server(hostname, username, password);

    return 0;
}