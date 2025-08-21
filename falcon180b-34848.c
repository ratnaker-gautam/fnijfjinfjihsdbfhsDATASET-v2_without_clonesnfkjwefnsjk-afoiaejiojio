//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_IP "192.168.1.100"
#define SERVER_PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *username = "anonymous";
    char *password = "password";
    char buffer[BUFFER_SIZE];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send username and password
    send(sockfd, username, strlen(username), 0);
    send(sockfd, password, strlen(password), 0);

    // Receive welcome message
    n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (n <= 0) {
        printf("Error receiving welcome message\n");
        exit(1);
    }
    printf("Welcome message: %s\n", buffer);

    // Change to binary mode
    send(sockfd, "TYPE I\r\n", strlen("TYPE I\r\n"), 0);

    // Send file name
    char filename[50] = "example.txt";
    send(sockfd, filename, strlen(filename), 0);

    // Send file contents
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    char file_contents[BUFFER_SIZE];
    while (fgets(file_contents, BUFFER_SIZE, fp)!= NULL) {
        send(sockfd, file_contents, strlen(file_contents), 0);
    }
    fclose(fp);

    // Close connection
    close(sockfd);

    return 0;
}