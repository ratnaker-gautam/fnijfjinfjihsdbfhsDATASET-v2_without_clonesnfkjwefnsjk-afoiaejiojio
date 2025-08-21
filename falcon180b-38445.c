//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char *ip_address = "127.0.0.1";
    int port = 21;
    char *username = "anonymous";
    char *password = "password";
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int bytes_sent;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, ip_address, &server_addr.sin_addr);
    server_addr.sin_port = htons(port);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send username
    bytes_sent = send(sock, username, strlen(username), 0);
    if (bytes_sent == -1) {
        printf("Error sending username\n");
        exit(1);
    }

    // Send password
    bytes_sent = send(sock, password, strlen(password), 0);
    if (bytes_sent == -1) {
        printf("Error sending password\n");
        exit(1);
    }

    // Receive response
    bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
    if (bytes_received == -1) {
        printf("Error receiving response\n");
        exit(1);
    }

    // Print response
    printf("Response: %s\n", buffer);

    // Close socket
    close(sock);

    return 0;
}