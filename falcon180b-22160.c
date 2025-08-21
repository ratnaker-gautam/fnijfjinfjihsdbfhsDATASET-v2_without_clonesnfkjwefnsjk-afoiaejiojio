//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_NODES 100
#define PORT 8080
#define BUFFER_SIZE 1024

int num_nodes = 0;
int node_ids[MAX_NODES];
int node_ports[MAX_NODES];
char node_ips[MAX_NODES][16];

void* broadcast_message(void* arg) {
    int sock = *(int*)arg;
    char message[BUFFER_SIZE];

    while (1) {
        memset(message, 0, BUFFER_SIZE);
        recv(sock, message, BUFFER_SIZE, 0);
        printf("Received message: %s\n", message);

        for (int i = 0; i < num_nodes; i++) {
            if (i!= node_ids[num_nodes - 1]) {
                send(node_ports[i], message, strlen(message), 0);
            }
        }
    }
}

void* receive_message(void* arg) {
    int sock = *(int*)arg;

    while (1) {
        char message[BUFFER_SIZE];
        recv(sock, message, BUFFER_SIZE, 0);
        printf("Received message: %s\n", message);
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));

    char message[BUFFER_SIZE];
    while (1) {
        printf("Enter message: ");
        fgets(message, BUFFER_SIZE, stdin);
        send(sock, message, strlen(message), 0);
    }

    return 0;
}