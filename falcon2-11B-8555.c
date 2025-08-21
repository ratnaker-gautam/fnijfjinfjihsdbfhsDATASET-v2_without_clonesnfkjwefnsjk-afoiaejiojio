//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 1234

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <server|client>\n", argv[0]);
        exit(1);
    }

    char* connection_mode = argv[1];
    if (strcmp(connection_mode, "server") == 0) {
        server();
    } else if (strcmp(connection_mode, "client") == 0) {
        client();
    } else {
        fprintf(stderr, "Invalid connection mode: %s\n", connection_mode);
        exit(1);
    }

    return 0;
}

void server() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(1);
    }

    int client_socket;
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_address_length);
        if (client_socket == -1) {
            perror("accept");
            exit(1);
        }

        char buffer[1024];
        int bytes_read = read(client_socket, buffer, sizeof(buffer));
        if (bytes_read == -1) {
            perror("read");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        int bytes_written = write(client_socket, "Message received\n", sizeof("Message received\n"));
        if (bytes_written == -1) {
            perror("write");
            exit(1);
        }

        close(client_socket);
    }
}

void client() {
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        perror("socket");
        exit(1);
    }

    struct hostent* server = gethostbyname("localhost");
    if (server == NULL) {
        fprintf(stderr, "Failed to resolve hostname\n");
        exit(1);
    }

    struct sockaddr_in server_address;
    memcpy((char*)&server_address, server->h_addr, server->h_length);
    server_address.sin_port = htons(PORT);

    if (connect(client_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        perror("connect");
        exit(1);
    }

    char buffer[1024];
    int bytes_written = write(client_socket, "Message to send\n", sizeof("Message to send\n"));
    if (bytes_written == -1) {
        perror("write");
        exit(1);
    }

    char response[1024];
    int bytes_read = read(client_socket, response, sizeof(response));
    if (bytes_read == -1) {
        perror("read");
        exit(1);
    }

    printf("Received: %s\n", response);

    close(client_socket);
}