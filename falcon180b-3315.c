//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE_SIZE 1024

int main() {

    int sock;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(110);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    // Send USER command
    sprintf(buffer, "USER %s\r\n", getlogin());
    send(sock, buffer, strlen(buffer), 0);

    // Read server response
    memset(buffer, 0, MAX_LINE_SIZE);
    if (recv(sock, buffer, MAX_LINE_SIZE, 0) == -1) {
        printf("Error receiving response\n");
        exit(1);
    }
    printf("Server response: %s\n", buffer);

    // Send PASS command
    sprintf(buffer, "PASS %s\r\n", getlogin());
    send(sock, buffer, strlen(buffer), 0);

    // Read server response
    memset(buffer, 0, MAX_LINE_SIZE);
    if (recv(sock, buffer, MAX_LINE_SIZE, 0) == -1) {
        printf("Error receiving response\n");
        exit(1);
    }
    printf("Server response: %s\n", buffer);

    // Send LIST command
    sprintf(buffer, "LIST\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Read server response
    memset(buffer, 0, MAX_LINE_SIZE);
    if (recv(sock, buffer, MAX_LINE_SIZE, 0) == -1) {
        printf("Error receiving response\n");
        exit(1);
    }
    printf("Server response: %s\n", buffer);

    // Close socket
    close(sock);

    return 0;
}