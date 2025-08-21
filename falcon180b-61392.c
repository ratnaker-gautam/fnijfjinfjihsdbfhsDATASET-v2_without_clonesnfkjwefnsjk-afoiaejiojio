//Falcon-180B DATASET v1.0 Category: Firewall ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define MAX_DATA_SIZE 1024

struct packet {
    char data[MAX_DATA_SIZE];
    int size;
};

void print_packet(struct packet *packet) {
    printf("Data: %s\n", packet->data);
    printf("Size: %d\n", packet->size);
}

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[MAX_DATA_SIZE];
    int bytes_received;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(1234);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 2;
    }

    if (listen(listen_socket, 5) == -1) {
        printf("Error listening on socket\n");
        return 3;
    }

    printf("Server listening on port 1234\n");

    while (1) {
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_DATA_SIZE);
            bytes_received = recv(client_socket, buffer, MAX_DATA_SIZE, 0);

            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                break;
            }

            struct packet packet;
            packet.size = bytes_received;
            strncpy(packet.data, buffer, packet.size);

            print_packet(&packet);

            send(client_socket, buffer, packet.size, 0);
        }

        close(client_socket);
    }

    close(listen_socket);

    return 0;
}