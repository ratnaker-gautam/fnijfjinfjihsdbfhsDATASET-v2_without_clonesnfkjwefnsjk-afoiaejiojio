//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

typedef struct {
    uint8_t start;
    uint8_t message[100];
    uint8_t stop;
} ShannonMessage;

void encode(ShannonMessage* message, const char* input) {
    memset(message, 0, sizeof(ShannonMessage));
    message->start = 0xAA;
    strncpy((char*)message->message, input, sizeof(message->message) - 1);
    message->message[sizeof(message->message) - 1] = 0;
    message->stop = 0xBB;
}

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection, IP: %s, Port: %d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        ShannonMessage client_message;
        recv(new_socket, &client_message, sizeof(client_message), 0);

        if (client_message.start == 0xAA && client_message.stop == 0xBB) {
            const char* input = client_message.message;
            ShannonMessage response;
            encode(&response, "Claude Shannon would be proud!");

            send(new_socket, &response, sizeof(response), 0);
        }

        close(new_socket);
    }

    return 0;
}