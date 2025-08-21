//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE_LEN 1024
#define SERVER_PORT 110
#define SERVER_IP "localhost"
#define USERNAME "username"
#define PASSWORD "password"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE_LEN];
    char response[MAX_LINE_LEN];
    char username[MAX_LINE_LEN];
    char password[MAX_LINE_LEN];
    char command[MAX_LINE_LEN];

    printf("Connecting to POP3 server...\n");

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket.\n");
        exit(1);
    }

    printf("Connecting to %s:%d...\n", SERVER_IP, SERVER_PORT);

    // Connect to server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    // Authenticate
    sprintf(command, "USER %s\r\n", USERNAME);
    send(sock, command, strlen(command), 0);
    recv(sock, response, MAX_LINE_LEN, 0);
    printf("Server response: %s\n", response);

    sprintf(command, "PASS %s\r\n", PASSWORD);
    send(sock, command, strlen(command), 0);
    recv(sock, response, MAX_LINE_LEN, 0);
    printf("Server response: %s\n", response);

    printf("Authenticated successfully.\n");

    // Get number of messages
    sprintf(command, "STAT\r\n");
    send(sock, command, strlen(command), 0);
    recv(sock, response, MAX_LINE_LEN, 0);
    printf("Server response: %s\n", response);

    int num_messages = atoi(response);
    printf("Number of messages: %d\n", num_messages);

    // Get message info
    for (int i = 1; i <= num_messages; i++) {
        sprintf(command, "LIST\r\n");
        send(sock, command, strlen(command), 0);
        recv(sock, response, MAX_LINE_LEN, 0);
        printf("Server response: %s\n", response);
    }

    // Close connection
    close(sock);

    return 0;
}