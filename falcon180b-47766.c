//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int opt = 1;
    int addrlen = sizeof(client_addr[0]);
    char buffer[BUFFER_SIZE];
    int max_client = 0;

    // Create socket
    if((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        printf("Error creating socket");
        exit(1);
    }

    // Set options on the socket
    if(setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
    {
        printf("Error setting socket options");
        exit(1);
    }

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if(bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if(listen(server_socket, MAX_CLIENTS) < 0)
    {
        printf("Error listening on socket");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    while(1)
    {
        // Accept incoming connections
        if((client_socket[max_client] = accept(server_socket, (struct sockaddr *)&client_addr[max_client], &addrlen)) < 0)
        {
            printf("Error accepting connection");
            exit(1);
        }

        // Increment the number of clients
        max_client++;

        // Send welcome message to client
        send(client_socket[max_client], "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

        // Fork a new process to handle the client
        if(fork() == 0)
        {
            // Child process to handle the client
            close(server_socket);
            char *input;
            while((input = fgets(buffer, BUFFER_SIZE, stdin))!= NULL)
            {
                // Send message to all clients
                for(int i = 0 ; i < max_client ; i++)
                {
                    send(client_socket[i], input, strlen(input), 0);
                }
            }
            close(client_socket[max_client]);
            exit(0);
        }
        else
        {
            // Parent process to continue listening for connections
            close(client_socket[max_client]);
        }
    }

    return 0;
}