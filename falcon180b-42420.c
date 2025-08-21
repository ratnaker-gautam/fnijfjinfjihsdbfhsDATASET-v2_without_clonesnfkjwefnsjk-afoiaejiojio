//Falcon-180B DATASET v1.0 Category: Networking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void error_handling(char *message);
void receive_message(int sock);
void send_message(int sock);

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage:./client <IP address>\n");
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
        error_handling("socket failed");

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
        error_handling("connect failed");

    char buffer[BUFFER_SIZE];
    send_message(sock);
    receive_message(sock);

    close(sock);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}

void receive_message(int sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);

    if (bytes_received == -1)
        error_handling("recv failed");

    printf("Received message: %s\n", buffer);
}

void send_message(int sock) {
    char message[] = "Hello from client";
    send(sock, message, strlen(message), 0);
}