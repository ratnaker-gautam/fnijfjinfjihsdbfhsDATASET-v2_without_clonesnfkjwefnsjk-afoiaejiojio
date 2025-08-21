//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    int port = 21;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    char *username = "anonymous";
    char *password = "password";

    // Send login credentials
    send(sock, username, strlen(username), 0);
    send(sock, "\r\n", 2, 0);

    send(sock, password, strlen(password), 0);
    send(sock, "\r\n", 2, 0);

    // Receive server response
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);

    if (bytes_received <= 0) {
        printf("Error receiving data from server\n");
        exit(1);
    }

    printf("Server response: %s\n", buffer);

    // Send file name
    char *filename = "example.txt";
    send(sock, filename, strlen(filename), 0);
    send(sock, "\r\n", 2, 0);

    // Receive server response
    memset(buffer, 0, BUFFER_SIZE);

    bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);

    if (bytes_received <= 0) {
        printf("Error receiving data from server\n");
        exit(1);
    }

    printf("Server response: %s\n", buffer);

    // Send file contents
    FILE *fp;
    char ch;
    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        send(sock, &ch, 1, 0);
    }

    fclose(fp);

    // Close socket
    close(sock);

    return 0;
}