//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct message {
    char *data;
    size_t length;
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return 1;
    }

    char buffer[1024];
    size_t recv_len = recv(sock, buffer, 1024, 0);
    if (recv_len < 0) {
        perror("Recv failed");
        return 1;
    }

    printf("Received message: %s\n", buffer);

    struct message msg = {
        .data = "Hello, server!",
        .length = strlen("Hello, server!")
    };

    send(sock, &msg, sizeof(msg), 0);

    char *send_buffer = "You said:";
    size_t send_len = strlen(send_buffer);
    send(sock, send_buffer, send_len, 0);

    close(sock);

    return 0;
}