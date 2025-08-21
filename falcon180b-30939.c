//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    // Set server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "localhost", &server.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    // Send username
    char username[20] = "username";
    send(sock, username, strlen(username), 0);

    // Send password
    char password[20] = "password";
    send(sock, password, strlen(password), 0);

    // Receive response
    int bytes_received;
    memset(buffer, 0, BUFFER_SIZE);
    while ((bytes_received = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("Response: %s\n", buffer);
        memset(buffer, 0, BUFFER_SIZE);
    }

    // Close socket
    close(sock);

    return 0;
}