//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void recv_msg(int sock);
void send_msg(int sock, char *message);
void handle_request(int sock, char *message);

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, 3);

    printf("Listening for incoming connections...\n");

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    char buffer[1024];
    recv_msg(client_sock);

    close(client_sock);

    return 0;
}

void recv_msg(int sock) {
    char buffer[1024];
    recv(sock, buffer, 1024, 0);
    printf("Received message: %s\n", buffer);

    char *message = strtok(buffer, "\n");
    while (message != NULL) {
        handle_request(sock, message);
        message = strtok(NULL, "\n");
    }
}

void send_msg(int sock, char *message) {
    send(sock, message, strlen(message), 0);
}

void handle_request(int sock, char *message) {
    if (strcmp(message, "GET /") == 0) {
        send_msg(sock, "Hello, world!");
    } else if (strcmp(message, "POST /") == 0) {
        char *post_message = strtok(message, "\n");
        send_msg(sock, post_message);
    } else {
        send_msg(sock, "Invalid request");
    }
}