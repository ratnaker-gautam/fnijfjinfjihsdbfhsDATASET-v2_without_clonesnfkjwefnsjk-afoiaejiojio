//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void recv_data(int sock);
void send_data(int sock);
void connect_client(int sock);
void disconnect_client(int sock);

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    printf("Listening for connections...\n");

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        recv_data(client_sock);
        send_data(client_sock);
        disconnect_client(client_sock);
    }

    close(sock);
    return 0;
}

void recv_data(int sock) {
    char buffer[1024];
    int bytes_received = recv(sock, buffer, 1024, 0);
    if (bytes_received < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }
    printf("Received message: %s\n", buffer);

    // Recursively call recv_data to receive more messages
    recv_data(sock);
}

void send_data(int sock) {
    char message[] = "Hello, client!";
    int bytes_sent = send(sock, message, strlen(message), 0);
    if (bytes_sent < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }
    printf("Sent message: %s\n", message);

    // Recursively call send_data to send more messages
    send_data(sock);
}

void connect_client(int sock) {
    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Client connected\n");
}

void disconnect_client(int sock) {
    shutdown(sock, SHUT_RDWR);
    close(sock);
    printf("Client disconnected\n");
}