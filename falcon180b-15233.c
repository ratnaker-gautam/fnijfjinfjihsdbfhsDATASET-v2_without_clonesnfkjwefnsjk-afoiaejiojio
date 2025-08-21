//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define SERVER_PORT 25

char *server_ip = "127.0.0.1";
int server_socket;
char message[BUF_SIZE];
char response[BUF_SIZE];

int main() {
    int client_socket;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int addrlen = sizeof(client_addr);
    int ret;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(server_ip);
    server_addr.sin_port = htons(SERVER_PORT);

    // Connect to server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    printf("Connected to server\n");

    // Receive server response
    if ((ret = recv(server_socket, response, BUF_SIZE, 0)) <= 0) {
        perror("recv");
        exit(1);
    }

    printf("Server response: %s\n", response);

    while (1) {
        printf("Enter message: ");
        fgets(message, BUF_SIZE, stdin);

        // Send message to server
        if ((ret = send(server_socket, message, strlen(message), 0)) <= 0) {
            perror("send");
            exit(1);
        }

        printf("Message sent\n");

        // Receive server response
        if ((ret = recv(server_socket, response, BUF_SIZE, 0)) <= 0) {
            perror("recv");
            exit(1);
        }

        printf("Server response: %s\n", response);
    }

    close(server_socket);
    return 0;
}