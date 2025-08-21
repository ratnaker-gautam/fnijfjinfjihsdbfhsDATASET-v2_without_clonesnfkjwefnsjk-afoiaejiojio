//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: configurable
// pop3_client.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110
#define POP3_USER "username"
#define POP3_PASS "password"

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Set up address structure
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(1);
    }

    // Send the USER command
    char cmd[1024];
    sprintf(cmd, "USER %s\r\n", POP3_USER);
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        perror("send() failed");
        exit(1);
    }

    // Send the PASS command
    sprintf(cmd, "PASS %s\r\n", POP3_PASS);
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        perror("send() failed");
        exit(1);
    }

    // Read the response
    char buf[1024];
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv() failed");
        exit(1);
    }

    // Print the response
    printf("Received response: %s\n", buf);

    // Close the socket
    close(sock);

    return 0;
}