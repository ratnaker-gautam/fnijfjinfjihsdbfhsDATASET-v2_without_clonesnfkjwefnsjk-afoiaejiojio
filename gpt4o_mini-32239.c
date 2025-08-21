//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define FTP_PORT 21

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE];
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server Response: %s", buffer);
}

void ftp_login(int sockfd, const char *user, const char *pass) {
    char command[BUFFER_SIZE];
    
    sprintf(command, "USER %s\r\n", user);
    send_command(sockfd, command);
    
    sprintf(command, "PASS %s\r\n", pass);
    send_command(sockfd, command);
}

void ftp_list(int sockfd) {
    char command[BUFFER_SIZE];
    sprintf(command, "PASV\r\n");
    send_command(sockfd, command);

    // Here is a simple implementation for sending the LIST command.
    sprintf(command, "LIST\r\n");
    send_command(sockfd, command);
}

void ftp_get(int sockfd, const char *filename) {
    char command[BUFFER_SIZE];
    sprintf(command, "RETR %s\r\n", filename);
    send_command(sockfd, command);
}

void ftp_put(int sockfd, const char *filename) {
    char command[BUFFER_SIZE];
    sprintf(command, "STOR %s\r\n", filename);
    send_command(sockfd, command);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(1);
    }

    char *hostname = argv[1];
    char *username = argv[2];
    char *password = argv[3];

    int sockfd;
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    // Connect to the FTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting");
    }

    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Log in to the FTP server
    ftp_login(sockfd, username, password);

    // List directory contents
    printf("Listing directory contents:\n");
    ftp_list(sockfd);

    // Shut down the connection
    close(sockfd);
    return 0;
}