//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>
#include <pthread.h>
#include <signal.h>

// Define constants
#define MAX_CLIENTS 10
#define BACKLOG 10
#define PORT 1234
#define MAX_PACKET_SIZE 1024

// Define structure for storing client information
typedef struct client_info {
    int sockfd;
    char name[50];
    char ip[50];
    int pid;
} client_info_t;

// Define structure for storing server information
typedef struct server_info {
    int server_fd;
    int num_clients;
    client_info_t clients[MAX_CLIENTS];
} server_info_t;

// Function to initialize the server
server_info_t init_server(void) {
    server_info_t server;

    server.server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server.server_fd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    server.num_clients = 0;

    if (bind(server.server_fd, (struct sockaddr*) &server.clients[0].ip, sizeof(server.clients[0].ip)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(server.server_fd, BACKLOG) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    return server;
}

// Function to handle incoming connections
void *handle_connection(void *ptr) {
    server_info_t *server = (server_info_t *) ptr;
    client_info_t *client = &server->clients[server->num_clients];
    int client_fd;

    if ((client_fd = accept(server->server_fd, NULL, NULL)) < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    if (server->num_clients >= MAX_CLIENTS) {
        close(client_fd);
        return NULL;
    }

    server->num_clients++;

    if (client->pid == 0) {
        printf("New client connected: %s\n", client->name);
        client->pid = getpid();
    }

    char buffer[MAX_PACKET_SIZE];
    int n;

    while ((n = read(client_fd, buffer, MAX_PACKET_SIZE)) > 0) {
        printf("Received: %s\n", buffer);
        send(client_fd, buffer, n, 0);
    }

    close(client_fd);
    return NULL;
}

// Function to handle incoming signals
void *signal_handler(void *ptr) {
    int signal = SIGINT;
    server_info_t *server = (server_info_t *) ptr;

    printf("Server received SIGINT signal\n");

    for (int i = 0; i < server->num_clients; i++) {
        close(server->clients[i].sockfd);
        server->clients[i].sockfd = -1;
    }

    close(server->server_fd);
    server->server_fd = -1;

    return NULL;
}

// Main function
int main(int argc, char *argv[]) {
    server_info_t server;

    server = init_server();

    pthread_t thread;

    if (pthread_create(&thread, NULL, handle_connection, &server) < 0) {
        perror("Error creating thread");
        exit(1);
    }

    pthread_create(&thread, NULL, signal_handler, &server);

    while (1) {
        sleep(1);
    }

    return 0;
}