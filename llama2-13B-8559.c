//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct message {
    char *data;
    size_t len;
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    size_t recv_len = recv(sock, buffer, 1024, 0);
    if (recv_len < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    struct message *message = (struct message *)buffer;
    printf("Received message: %s\n", message->data);

    char *data = "Hello, server!";
    size_t len = strlen(data);
    send(sock, data, len, 0);

    char *new_data = "You said:";
    size_t new_len = strlen(new_data);
    send(sock, new_data, new_len, 0);

    close(sock);
    return 0;
}