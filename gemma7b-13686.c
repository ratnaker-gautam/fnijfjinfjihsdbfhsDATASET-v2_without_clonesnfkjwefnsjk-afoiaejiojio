//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main()
{
    int server_sock, client_sock, new_client_sock;
    char buf[1024];
    int client_list[MAX_CLIENTS];
    int num_clients = 0;

    // Create a socket
    server_sock = socket(AF_INET, SOCK_STREAM, htons(65535));

    // Bind the socket to a port
    bind(server_sock, NULL, 0);

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        new_client_sock = accept(server_sock, NULL, NULL);

        // Add the client to the list
        client_list[num_clients] = new_client_sock;
        num_clients++;

        // Send a welcome message to the client
        write(client_list[num_clients - 1], "Welcome to the C Chat server!", 34);

        // Listen for messages from the client
        while (1)
        {
            // Receive a message from the client
            read(client_list[num_clients - 1], buf, 1024);

            // Broadcast the message to all clients
            for (int i = 0; i < num_clients; i++)
            {
                if (client_list[i] != client_list[num_clients - 1])
                {
                    write(client_list[i], buf, 1024);
                }
            }

            // Check if the client has disconnected
            if (strcmp(buf, "Goodbye") == 0)
            {
                // Remove the client from the list
                for (int i = num_clients - 1; i >= 0; i--)
                {
                    if (client_list[i] == client_list[num_clients - 1])
                    {
                        close(client_list[i]);
                        client_list[i] = -1;
                        num_clients--;
                    }
                }

                break;
            }
        }

        close(new_client_sock);
    }

    return 0;
}