//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h> // For socket functions
#include <unistd.h>    // For close()
#include <netinet/in.h> // For sockaddr_in

#define BUFFER_SIZE 1024
#define FTP_PORT 21

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int connect_to_ftp(const char *hostname) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        error("Invalid address / Address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    return sockfd;
}

void send_command(int sockfd, const char *command) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2); // FTP commands end with CRLF
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int bytes;

    while ((bytes = read(sockfd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes] = '\0'; // Null-terminate buffer
        printf("%s", buffer);
        if (buffer[bytes - 1] == '\n') {
            break;
        }
    }

    if (bytes < 0) {
        error("ERROR reading from socket");
    }
}

void login(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sockfd, command);
    receive_response(sockfd);

    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sockfd, command);
    receive_response(sockfd);
}

void list_files(int sockfd) {
    send_command(sockfd, "PASV");
    receive_response(sockfd); // Get response with IP and port

    // In a full implementation, you would need to parse the address from the response
    // and connect to the data port. This simple example skips that for brevity.

    send_command(sockfd, "LIST");
    receive_response(sockfd);
}

void quit_ftp(int sockfd) {
    send_command(sockfd, "QUIT");
    receive_response(sockfd);
    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sockfd = connect_to_ftp(hostname);
    receive_response(sockfd); // Receive the server's greeting message

    login(sockfd, username, password); // Login to FTP server
    list_files(sockfd); // List files in the current directory
    quit_ftp(sockfd); // Disconnect from the server

    return EXIT_SUCCESS;
}