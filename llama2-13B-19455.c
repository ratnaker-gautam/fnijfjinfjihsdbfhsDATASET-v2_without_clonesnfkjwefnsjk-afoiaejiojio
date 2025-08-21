//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

void recv_message(int sock);
void send_message(int sock, char *message);
void handle_message(int sock, char *message);

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    while (1) {
        recv_message(sock);
    }

    return 0;
}

void recv_message(int sock) {
    char buffer[1024];
    int len = recv(sock, buffer, 1024, 0);
    if (len < 0) {
        perror("recv failed");
        exit(1);
    }

    char *message = strtok(buffer, "\n");
    while (message != NULL) {
        handle_message(sock, message);
        message = strtok(NULL, "\n");
    }
}

void send_message(int sock, char *message) {
    send(sock, message, strlen(message), 0);
}

void handle_message(int sock, char *message) {
    if (strcmp(message, "Hello") == 0) {
        send_message(sock, "Hello again!");
    } else if (strcmp(message, "Goodbye") == 0) {
        close(sock);
    } else {
        send_message(sock, "I didn't understand.");
    }
}