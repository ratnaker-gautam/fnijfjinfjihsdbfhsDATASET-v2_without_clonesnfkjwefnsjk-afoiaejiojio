//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER "imap.example.com"
#define PORT 993
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *command, char *response) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "%s\n", command);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
}

void connect_to_server(int *sockfd) {
    struct sockaddr_in serv_addr;
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert server's IP to binary format
    if (inet_pton(AF_INET, SERVER, &serv_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    if (connect(*sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Oh, sweet connection! To our fateful server we go!\n");
}

void authenticate_user(int sockfd, const char *username, const char *password) {
    char response[BUFFER_SIZE];
    
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "A1 LOGIN %s %s", username, password);
    send_command(sockfd, command, response);
    printf("%s\n", response);
    
    if (strstr(response, "OK") == NULL) {
        fprintf(stderr, "Authentication failed, oh woe is me!\n");
        exit(EXIT_FAILURE);
    }
}

void fetch_emails(int sockfd) {
    char response[BUFFER_SIZE];
    send_command(sockfd, "A2 SELECT INBOX", response);
    printf("%s\n", response);
    
    send_command(sockfd, "A3 FETCH 1:* (ENVELOPE)", response);
    printf("Fetch'd love letters: %s\n", response);
}

void disconnect_from_server(int sockfd) {
    char response[BUFFER_SIZE];
    send_command(sockfd, "A4 LOGOUT", response);
    printf("%s\n", response);
    close(sockfd);
    printf("Alas, our time together has come to an end. Farewell, Server!\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    int sockfd;
    connect_to_server(&sockfd);
    authenticate_user(sockfd, argv[1], argv[2]);
    fetch_emails(sockfd);
    disconnect_from_server(sockfd);
    
    return EXIT_SUCCESS;
}