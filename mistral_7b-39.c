//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT_MIN 1
#define PORT_MAX 65535

int main(int argc, char *argv[]) {
    int socket_desc, read_size;
    struct sockaddr_in server;
    char buffer[256];
    int port;

    if (argc != 2) {
        printf("Usage: %s <target_ip>\n", argv[0]);
        exit(1);
    }

    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1) {
        perror("Could not create socket");
        exit(1);
    }

    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_family = AF_INET;
    server.sin_port = htons(0);

    if (bind(socket_desc, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind failed. Error is: ");
        exit(1);
    }

    for (port = PORT_MIN; port <= PORT_MAX; port++) {
        server.sin_port = htons(port);
        if (connect(socket_desc, (struct sockaddr *)&server, sizeof(server)) < 0) {
            continue;
        }

        send(socket_desc, "ITISABLESSEDTHINGTOBEABLETOFOLLOWOUTASCIENTCURIOUSITY", 44, 0);
        read_size = recv(socket_desc, buffer, 256, 0);
        if (read_size <= 0) {
            perror("Receive failed");
            continue;
        }

        printf("Port %d open, received: %s\n", port, buffer);
        close(socket_desc);
        socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    }

    close(socket_desc);
    return 0;
}