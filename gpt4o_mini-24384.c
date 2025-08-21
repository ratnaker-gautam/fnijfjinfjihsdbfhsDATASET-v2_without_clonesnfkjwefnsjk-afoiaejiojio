//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 256
#define VAULTS 3

// Function prototypes
void *handle_client(void *client_socket);
void send_data_vaults(int client_socket);
char *simulate_data_extraction(int vault_id);

// Simulate data vault inventory
const char *vaults[VAULTS] = {
    "Vault Alpha: Highly Classified Military Secrets.",
    "Vault Beta: Experimental Cybernetic Enhancements.",
    "Vault Gamma: Corporate Espionage Data."
};

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    socklen_t addr_len = sizeof(address);
    
    // Creating socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed.");
        exit(EXIT_FAILURE);
    }

    // Setting up the server address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failure.");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failure.");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("CyberCorp Server up and running. Listening on port %d...\n", PORT);

    while (1) {
        // Accepting incoming connections
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, &addr_len)) < 0) {
            perror("Accept failure.");
            continue;
        }
        printf("Connection established with a hacker...\n");

        // Creating a thread to handle the client
        pthread_t tid;
        if (pthread_create(&tid, NULL, handle_client, (void *)(long)client_socket) != 0) {
            perror("Thread creation failed.");
            close(client_socket);
        }
        pthread_detach(tid); // Detaching the thread
    }

    close(server_fd);
    return 0;
}

// Function to handle client requests
void *handle_client(void *client_socket) {
    int sock = (int)(long)client_socket;
    char buffer[BUFFER_SIZE];

    send_data_vaults(sock);

    // Closing the socket
    close(sock);
    return NULL;
}

// Function to send data vault information to the client
void send_data_vaults(int client_socket) {
    for (int i = 0; i < VAULTS; i++) {
        printf("Sending data vault to hacker: %s\n", vaults[i]);
        send(client_socket, vaults[i], strlen(vaults[i]), 0);
        sleep(1); // Simulate delay in data transfer
    }
    close(client_socket);
}

// Simulate data extraction from a vault
char *simulate_data_extraction(int vault_id) {
    char *data = malloc(BUFFER_SIZE);
    snprintf(data, BUFFER_SIZE, "Hacker successfully extracted from %s", vaults[vault_id]);
    return data;
}