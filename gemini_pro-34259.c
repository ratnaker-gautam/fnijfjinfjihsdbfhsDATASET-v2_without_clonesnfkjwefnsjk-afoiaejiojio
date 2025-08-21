//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <hostname> <file>\n", argv[0]);
        return 1;
    }

    char *hostname = argv[1];
    char *file = argv[2];

    int sockfd;
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Set up the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert the hostname to an IP address
    if (inet_pton(AF_INET, hostname, &serv_addr.sin_addr) == -1) {
        perror("inet_pton");
        return 1;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("connect");
        return 1;
    }

    // Send the username and password
    char *username = "user";
    char *password = "password";

    char buffer[BUFFER_SIZE];
    snprintf(buffer, BUFFER_SIZE, "USER %s\r\n", username);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return 1;
    }

    memset(buffer, 0, BUFFER_SIZE);
    if (recv(sockfd, buffer, BUFFER_SIZE, 0) == -1) {
        perror("recv");
        return 1;
    }

    if (strstr(buffer, "331 Password required") == NULL) {
        printf("Error: Unexpected response from server: %s\n", buffer);
        return 1;
    }

    snprintf(buffer, BUFFER_SIZE, "PASS %s\r\n", password);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return 1;
    }

    memset(buffer, 0, BUFFER_SIZE);
    if (recv(sockfd, buffer, BUFFER_SIZE, 0) == -1) {
        perror("recv");
        return 1;
    }

    if (strstr(buffer, "230 Login successful") == NULL) {
        printf("Error: Unexpected response from server: %s\n", buffer);
        return 1;
    }

    // Send the RETR command
    snprintf(buffer, BUFFER_SIZE, "RETR %s\r\n", file);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the file data
    FILE *fp = fopen(file, "wb");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    int bytes_received;
    while ((bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        fwrite(buffer, 1, bytes_received, fp);
    }

    fclose(fp);

    // Close the socket
    close(sockfd);

    return 0;
}