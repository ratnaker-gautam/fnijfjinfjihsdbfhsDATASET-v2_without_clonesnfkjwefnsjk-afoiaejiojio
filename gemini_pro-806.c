//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <time.h>

// Constants
#define MAX_CLIENTS 5
#define MAX_MSG_SIZE 1024
#define PORT 8080

// Introspection variables
static const char *introspection_vars[] = {
    "MAX_CLIENTS", "MAX_MSG_SIZE", "PORT",
    NULL
};

// Chat server
int main(int argc, char **argv)
{
    // Initialize introspection
    printf("Introspection variables:\n");
    for (const char **var = introspection_vars; *var; var++)
        printf("%s: %s\n", *var, getenv(*var));
    printf("\n");

    // Welcome message
    printf("Welcome to the chat server!\n");

    // Socket setup
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(client_addr);
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    // Client handling
    fd_set read_fds;
    int max_fd = server_socket;
    int clients[MAX_CLIENTS] = {0};
    while (1) {
        FD_ZERO(&read_fds);
        FD_SET(server_socket, &read_fds);
        for (int i = 0; i < MAX_CLIENTS; i++)
            if (clients[i] > 0)
                FD_SET(clients[i], &read_fds);
        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(1);
        }

        // New client connection
        if (FD_ISSET(server_socket, &read_fds)) {
            if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) == -1) {
                perror("accept");
                exit(1);
            }
            printf("New client connected: %s:%d\n",
                inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
            for (int i = 0; i < MAX_CLIENTS; i++)
                if (clients[i] == 0) {
                    clients[i] = client_socket;
                    break;
                }
            if (max_fd < client_socket)
                max_fd = client_socket;
        }

        // Existing client message
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (FD_ISSET(clients[i], &read_fds)) {
                char msg[MAX_MSG_SIZE + 1] = {0};
                int msg_len = recv(clients[i], msg, MAX_MSG_SIZE, 0);
                if (msg_len == -1) {
                    perror("recv");
                    exit(1);
                }
                if (msg_len == 0) {
                    printf("Client disconnected: %s:%d\n",
                        inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                    close(clients[i]);
                    clients[i] = 0;
                } else {
                    msg[msg_len] = '\0';
                    printf("Message from client: %s\n", msg);
                    for (int j = 0; j < MAX_CLIENTS; j++)
                        if (clients[j] > 0 && clients[j] != clients[i])
                            send(clients[j], msg, strlen(msg), 0);
                }
            }
        }
    }

    // Cleanup
    for (int i = 0; i < MAX_CLIENTS; i++)
        if (clients[i] > 0)
            close(clients[i]);
    close(server_socket);

    // Goodbye message
    printf("Goodbye!\n");

    return 0;
}