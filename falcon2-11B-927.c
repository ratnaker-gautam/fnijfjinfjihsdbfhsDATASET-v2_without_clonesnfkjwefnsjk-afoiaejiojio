//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <fcntl.h>

#define PORT 8080
#define MAX_PACKET_SIZE 1024

void handle_client(int client_socket) {
    char packet[MAX_PACKET_SIZE];
    int packet_size;

    while (1) {
        if (read(client_socket, &packet_size, sizeof(packet_size)) < 0) {
            printf("Error reading packet size\n");
            return;
        }

        if (packet_size <= 0) {
            printf("Client disconnected\n");
            return;
        }

        if (read(client_socket, packet, packet_size) < 0) {
            printf("Error reading packet\n");
            return;
        }

        if (packet[0] == 'A' && packet[1] == 'C' && packet[2] == 'K') {
            printf("Intrusion detected!\n");
            close(client_socket);
            return;
        }

        printf("Received packet: %s\n", packet);
    }
}

int main(int argc, char *argv[]) {
    int server_socket;
    struct sockaddr_in server_addr;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(server_socket, 5) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    while (1) {
        int client_socket;

        if ((client_socket = accept(server_socket, NULL, NULL)) < 0) {
            perror("Error accepting client connection");
            exit(1);
        }

        handle_client(client_socket);
    }

    close(server_socket);

    return 0;
}