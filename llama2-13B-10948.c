//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

struct message {
    char *data;
    int length;
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect failed");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    while (1) {
        printf("Client> ");
        fgets(buffer, 1024, stdin);
        struct message message;
        message.data = buffer;
        message.length = strlen(buffer);
        send(sock, &message, sizeof(message), 0);

        struct message received_message;
        recv(sock, &received_message, sizeof(received_message), 0);
        printf("Server> %s\n", received_message.data);
    }

    close(sock);
    return 0;
}

// Function to send a message
void send_message(int sock, struct message message) {
    send(sock, &message, sizeof(message), 0);
}

// Function to receive a message
struct message receive_message(int sock) {
    struct message message;
    recv(sock, &message, sizeof(message), 0);
    return message;
}