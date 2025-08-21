//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CONN 1024
#define MAX_PACKET_LEN 1024

struct conn {
    int sock;
    struct sockaddr_in client_addr;
    char client_name[50];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    printf("Server listening on port %d...\n", server_addr.sin_port);

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept() failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    getpeername(client_sock, (struct sockaddr*) &client_addr, &client_addr_len);

    char client_name[50];
    printf("Client connected from IP address %s and port %d...\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Puzzle: the client sends a packet with the message "Hello, world!".
    // The firewall should block the packet and print an error message.
    // Hint: use the `recv()` function to receive the packet, and the `send()`
    // function to send an error message back to the client.

    char packet[MAX_PACKET_LEN];
    recv(client_sock, packet, MAX_PACKET_LEN, 0);

    if (strcmp(packet, "Hello, world!") == 0) {
        send(client_sock, "Error: invalid packet\n", 13, 0);
    }

    close(client_sock);

    return 0;
}