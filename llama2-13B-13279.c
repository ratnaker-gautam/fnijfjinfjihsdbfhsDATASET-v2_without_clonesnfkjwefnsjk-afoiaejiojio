//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CLIENTS 100
#define PORT 8080

struct client_info {
    int sock;
    struct sockaddr_in client_addr;
};

int main(int argc, char *argv[]) {
    int master_sock, slave_sock;
    struct sockaddr_in master_addr, slave_addr;
    socklen_t client_len = sizeof(struct sockaddr_in);
    int clients[MAX_CLIENTS];

    // Initialize master socket
    master_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (master_sock < 0) {
        perror("Error creating master socket");
        exit(1);
    }

    // Set up master address
    memset(&master_addr, 0, sizeof(master_addr));
    master_addr.sin_family = AF_INET;
    master_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &master_addr.sin_addr);

    // Bind master socket
    if (bind(master_sock, (struct sockaddr *)&master_addr, sizeof(master_addr)) < 0) {
        perror("Error binding master socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(master_sock, MAX_CLIENTS) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Fork slave process
    pid_t slave_pid = fork();
    if (slave_pid < 0) {
        perror("Error creating slave process");
        exit(1);
    }

    // If slave process, set up slave address and connect to master
    if (slave_pid > 0) {
        slave_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (slave_sock < 0) {
            perror("Error creating slave socket");
            exit(1);
        }

        memset(&slave_addr, 0, sizeof(slave_addr));
        slave_addr.sin_family = AF_INET;
        slave_addr.sin_port = htons(PORT);
        inet_pton(AF_INET, "127.0.0.1", &slave_addr.sin_addr);

        connect(slave_sock, (struct sockaddr *)&master_addr, sizeof(master_addr));
    }

    // Main loop for master process
    while (1) {
        // Accept incoming client connection
        int client_sock = accept(master_sock, (struct sockaddr *)&client_len, NULL);
        if (client_sock < 0) {
            perror("Error accepting client connection");
            exit(1);
        }

        // Add client to client array
        clients[0] = client_sock;

        // If slave process, send client information to slave
        if (slave_pid > 0) {
            send(slave_sock, clients, sizeof(int), 0);
        }

        // Close client socket
        close(client_sock);
    }

    // Exit slave process
    if (slave_pid > 0) {
        exit(0);
    }

    return 0;
}