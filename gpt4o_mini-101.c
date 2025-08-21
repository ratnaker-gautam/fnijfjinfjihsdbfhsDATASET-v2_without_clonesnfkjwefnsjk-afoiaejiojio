//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>

#define PORT 8888
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void handle_client(int client_socket, fd_set *master_set, int *max_sd) {
    char buffer[BUFFER_SIZE];
    int bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
    
    if (bytes_read <= 0) {
        if (bytes_read == 0) {
            printf("Client disconnected\n");
        } else {
            perror("recv failed");
        }
        close(client_socket);
        FD_CLR(client_socket, master_set);
    } else {
        buffer[bytes_read] = '\0'; // Null-terminate the received string
        printf("Client: %s\n", buffer);
        
        // Echo the message back to all clients
        for (int i = 0; i <= *max_sd; i++) {
            if (FD_ISSET(i, master_set) && i != client_socket) {
                send(i, buffer, bytes_read, 0);
            }
        }
    }
}

int main() {
    int server_socket, client_socket, max_sd, activity, new_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    fd_set master_set, read_fds;
    int client_sockets[MAX_CLIENTS] = {0};
    
    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Listen for connections
    if (listen(server_socket, 3) == -1) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Listening on port %d\n", PORT);
    
    // Initialize the master set
    FD_ZERO(&master_set);
    FD_SET(server_socket, &master_set);
    max_sd = server_socket;

    while (1) {
        read_fds = master_set; // Copy master set for select
        activity = select(max_sd + 1, &read_fds, NULL, NULL, NULL);
        
        if (activity < 0) {
            perror("select() error");
            continue;
        }

        // Check if there's activity on the server socket (new connection)
        if (FD_ISSET(server_socket, &read_fds)) {
            if ((new_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
                perror("Acceptance failed");
                continue;
            }
            printf("New client connected: socket fd %d\n", new_socket);
            
            // Add new socket to master set
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_sockets[i] == 0) {
                    client_sockets[i] = new_socket;
                    break;
                }
            }
            FD_SET(new_socket, &master_set);
            if (new_socket > max_sd) {
                max_sd = new_socket;
            }
        }
        
        // Check all clients for incoming messages
        for (int i = 0; i < MAX_CLIENTS; i++) {
            client_socket = client_sockets[i];

            if (FD_ISSET(client_socket, &read_fds)) {
                handle_client(client_socket, &master_set, &max_sd);
            }
        }
    }

    return 0;
}