//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 21
#define BUFFER_SIZE 1024

void error(const char *message) {
    perror(message);
    exit(1);
}

void receive_file(int socket, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        error("Failed to open file for writing");
    }

    char buffer[BUFFER_SIZE];
    int bytes;
    while ((bytes = recv(socket, buffer, sizeof(buffer), 0)) > 0) {
        fwrite(buffer, sizeof(char), bytes, fp);
    }

    fclose(fp);
    printf("File received: %s\n", filename);
}

void list_files(int socket) {
    char buffer[BUFFER_SIZE];
    recv(socket, buffer, sizeof(buffer), 0);
    printf("Server: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <filename>\n", argv[0]);
        exit(1);
    }
    
    const char *hostname = argv[1];
    const char *filename = argv[2];

    int sockfd;
    struct sockaddr_in server_addr;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Failed to create socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        error("Invalid address / Address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s\n", buffer);

    // This is where you would send the USER and PASS commands to log in
    // We will skip this for this example.

    // Sending LIST command
    send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);
    list_files(sockfd);

    // Now we attempt to download a file
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "RETR %s\r\n", filename);
    send(sockfd, command, strlen(command), 0);

    // Receive File
    receive_file(sockfd, filename);

    send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s\n", buffer);

    close(sockfd);
    return 0;
}