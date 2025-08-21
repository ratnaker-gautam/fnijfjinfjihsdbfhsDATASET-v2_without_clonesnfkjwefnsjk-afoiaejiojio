//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <signal.h>

#define MAX_CLIENTS 100
#define BUFFER_SIZE 1024
#define PORT 8080

typedef struct {
    int id;
    char status[16];
    int latency;  // in milliseconds
    int bandwidth;  // in kbps
} client_t;

client_t clients[MAX_CLIENTS];
int client_count = 0;

void add_client(int id, const char* status, int latency, int bandwidth) {
    if (client_count < MAX_CLIENTS) {
        clients[client_count].id = id;
        strcpy(clients[client_count].status, status);
        clients[client_count].latency = latency;
        clients[client_count].bandwidth = bandwidth;
        client_count++;
    } else {
        printf("Max clients reached, unable to add client.\n");
    }
}

void remove_client(int id) {
    for (int i = 0; i < client_count; i++) {
        if (clients[i].id == id) {
            for (int j = i; j < client_count - 1; j++) {
                clients[j] = clients[j + 1];
            }
            client_count--;
            printf("Client %d removed.\n", id);
            return;
        }
    }
    printf("Client %d not found.\n", id);
}

void print_client_status() {
    printf("Current Client Status:\n");
    printf("ID\tStatus\tLatency (ms)\tBandwidth (kbps)\n");
    for (int i = 0; i < client_count; i++) {
        printf("%d\t%s\t%d\t\t%d\n", clients[i].id, clients[i].status, clients[i].latency, clients[i].bandwidth);
    }
}

void signal_handler(int signum) {
    printf("\nReceived signal %d, terminating program...\n", signum);
    exit(0);
}

void measure_qos(int client_socket) {
    // Simulated measurement logic
    srand(time(NULL));
    int latency = rand() % 100 + 1;  // Random latency between 1 and 100 ms
    int bandwidth = (rand() % 100) * 10 + 50; // Random bandwidth between 50 and 1000 kbps

    char buffer[BUFFER_SIZE];
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        perror("Failed to receive data");
        close(client_socket);
        return;
    }

    int client_id = atoi(buffer); // Assuming that the client sends its ID as the first message
    add_client(client_id, "Active", latency, bandwidth);
    print_client_status();
}

int main() {
    signal(SIGINT, signal_handler);
    
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Network QoS Monitor running on port %d...\n", PORT);

    while (1) {
        printf("Waiting for client connection...\n");
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }
        
        printf("Client connected!\n");
        measure_qos(new_socket);
        close(new_socket);
    }

    return 0;
}