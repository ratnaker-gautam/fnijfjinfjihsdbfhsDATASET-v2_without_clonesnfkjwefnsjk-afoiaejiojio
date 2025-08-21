//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // Check if the number of arguments is correct
    if (argc != 3) {
        printf("Usage: %s <hostname> <username> <password>\n", argv[0]);
        return 1;
    }

    // Get the hostname, username and password from the command line arguments
    char *hostname = argv[1];
    char *username = argv[2];
    char *password = argv[3];

    // Create a socket for the POP3 connection
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set up the address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    // Connect to the POP3 server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send the username and password to the server
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "USER %s\r\n", username);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }
    sprintf(buffer, "PASS %s\r\n", password);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the response from the server
    char response[BUFFER_SIZE];
    if (recv(sock, response, BUFFER_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Check if the response is positive
    if (strstr(response, "+OK") == NULL) {
        printf("Authentication failed\n");
        return 1;
    }

    // Get the list of messages
    sprintf(buffer, "LIST\r\n");
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the list of messages
    if (recv(sock, response, BUFFER_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Print the list of messages
    printf("Messages:\n");
    char *token = strtok(response, "\n");
    while (token != NULL) {
        printf("%s\n", token);
        token = strtok(NULL, "\n");
    }

    // Close the socket
    close(sock);

    return 0;
}