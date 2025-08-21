//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <errno.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

int client_sockets[MAX_CLIENTS];

void broadcast_message(int sender_socket, const char *message)
{
    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (client_sockets[i] != 0 && client_sockets[i] != sender_socket)
        {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
}

void handle_client(int client_socket)
{
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0)) > 0)
    {
        buffer[bytes_read] = '\0';
        printf("Client: %s\n", buffer);
        broadcast_message(client_socket, buffer);
    }

    // Client has disconnected
    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (client_sockets[i] == client_socket)
        {
            client_sockets[i] = 0;
            break;
        }
    }

    close(client_socket);
}

void sigchld_handler(int signo)
{
    (void) signo; // Prevent unused variable warning
    while (waitpid(-1, NULL, WNOHANG) > 0) {}
}

int main()
{
    signal(SIGCHLD, sigchld_handler);

    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_len = sizeof(client_address);
    
    // Initialize client sockets
    memset(client_sockets, 0, sizeof(client_sockets));
    
    // Create the server socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    
    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
    {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0)
    {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);
    
    while (1)
    {
        // Accept a new client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len)) < 0)
        {
            perror("Accept failed");
            continue;
        }
        
        // Add the client socket to the client sockets array
        for (int i = 0; i < MAX_CLIENTS; i++)
        {
            if (client_sockets[i] == 0)
            {
                client_sockets[i] = client_socket;
                break;
            }
        }

        // Fork a new process to handle the client
        if (fork() == 0)
        {
            // Child process
            close(server_socket); // Child doesn't need the server socket
            handle_client(client_socket);
            exit(0);
        }
        else
        {
            // Parent process
            close(client_socket); // Parent doesn't need the client socket
        }
    }
    
    close(server_socket);
    return 0;
}