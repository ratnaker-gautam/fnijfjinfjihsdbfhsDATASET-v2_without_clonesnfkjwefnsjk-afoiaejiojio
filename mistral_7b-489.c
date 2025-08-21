//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: automated
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 4321
#define BUFFER_SIZE 1024

typedef struct {
    socklen_t addrlen;
    struct sockaddr_in server_addr;
} server_addr_t;

typedef struct {
    int socket_desc;
    char recv_buf[BUFFER_SIZE];
} socket_t;

static void print_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

static int create_socket() {
    int socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc < 0) {
        print_error("socket creation error");
    }
    return socket_desc;
}

static void connect_to_server(socket_t *socket) {
    server_addr_t server_info = {.addrlen = sizeof(server_info.server_addr)};
    inet_pton(AF_INET, "127.0.0.1", &server_info.server_addr.sin_addr);
    server_info.server_addr.sin_family = AF_INET;
    server_info.server_addr.sin_port = htons(SERVER_PORT);

    if (connect(socket->socket_desc, (struct sockaddr *)&server_info.server_addr, sizeof(server_info.server_addr)) < 0) {
        print_error("connection failed");
    }
}

static void send_message(socket_t *socket, const char *message) {
    int sent_bytes = send(socket->socket_desc, message, strlen(message), 0);
    if (sent_bytes < 0) {
        print_error("send failed");
    }
}

static void receive_message(socket_t *socket) {
    int received_bytes = recv(socket->socket_desc, socket->recv_buf, BUFFER_SIZE, 0);
    if (received_bytes <= 0) {
        print_error("receive failed");
    } else {
        printf("Received message: %s\n", socket->recv_buf);
    }
}

int main() {
    socket_t client_socket = {.socket_desc = -1};

    client_socket.socket_desc = create_socket();
    connect_to_server(&client_socket);

    char *hello_message = "Hello, Server!";
    send_message(&client_socket, hello_message);

    while (true) {
        receive_message(&client_socket);
        // Process incoming message
    }

    close(client_socket.socket_desc);
    return EXIT_SUCCESS;
}