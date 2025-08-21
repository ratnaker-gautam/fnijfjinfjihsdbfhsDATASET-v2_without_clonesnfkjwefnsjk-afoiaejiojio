//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "localhost"
#define PORT 110
#define USER "username"
#define PASS "password"
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, ret;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    // Connect to server
    ret = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Authenticate with server
    char *auth = "USER " USER "\r\n";
    ret = send(sock, auth, strlen(auth), 0);
    if (ret == -1) {
        printf("Error sending USER command\n");
        exit(1);
    }

    char *pass = "PASS " PASS "\r\n";
    ret = send(sock, pass, strlen(pass), 0);
    if (ret == -1) {
        printf("Error sending PASS command\n");
        exit(1);
    }

    // Receive server response
    memset(buffer, 0, BUFFER_SIZE);
    ret = recv(sock, buffer, BUFFER_SIZE, 0);
    if (ret == -1) {
        printf("Error receiving server response\n");
        exit(1);
    }

    printf("Server response: %s", buffer);

    // Close socket
    close(sock);

    return 0;
}