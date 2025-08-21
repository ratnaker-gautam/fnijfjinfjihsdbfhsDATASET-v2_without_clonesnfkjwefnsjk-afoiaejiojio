//Falcon-180B DATASET v1.0 Category: Firewall ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024

struct packet {
    char data[BUFFER_SIZE];
    int length;
};

void *handle_packet(void *arg) {
    struct packet *packet = (struct packet *) arg;
    printf("Received packet: %s\n", packet->data);
}

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    pthread_t thread_id;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 5) < 0) {
        printf("Error listening on socket\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        new_socket = accept(server_socket, (struct sockaddr *) &client_addr, &addrlen);

        if (new_socket < 0) {
            printf("Error accepting connection\n");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        memset(buffer, 0, BUFFER_SIZE);
        while (recv(new_socket, buffer, BUFFER_SIZE, 0) > 0) {
            struct packet packet;
            packet.length = strlen(buffer);
            strcpy(packet.data, buffer);

            pthread_create(&thread_id, NULL, handle_packet, &packet);

            memset(buffer, 0, BUFFER_SIZE);
        }

        close(new_socket);
    }

    return 0;
}