//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <pthread.h>
#include <signal.h>

#define BACKLOG 5
#define PORT 8080
#define MAX_LENGTH 100

void *server(void *arg);
void client_handler(int client_socket);
void signal_handler(int signum);

int main()
{
    int server_socket, client_socket, portno, valread, i;
    struct sockaddr_in serv_addr, cli_addr;
    pthread_t thread;
    char buffer[MAX_LENGTH];

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    // Assign server's address structure
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind socket to port 8080
    if (bind(server_socket, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    // Listen on socket
    listen(server_socket, BACKLOG);
    printf("Server is listening on port %d\n", PORT);

    while (1) {
        printf("Waiting for connections...\n");
        client_socket = accept(server_socket, (struct sockaddr *) &cli_addr, (socklen_t *) &valread);
        if (client_socket < 0) {
            perror("Accept failed");
            exit(1);
        }
        printf("Connected to: %s\n", inet_ntoa(cli_addr.sin_addr));

        // Spawn thread for handling client connection
        if (pthread_create(&thread, NULL, client_handler, (void *) client_socket)) {
            perror("pthread_create");
            exit(1);
        }
    }

    return 0;
}

void *server(void *arg)
{
    // Callback for handling client connections
    client_handler((int) arg);
    return NULL;
}

void client_handler(int client_socket)
{
    int valread, i;
    char buffer[MAX_LENGTH];

    while (1) {
        // Read data from client
        valread = read(client_socket, buffer, MAX_LENGTH);
        if (valread < 0) {
            perror("Read failed");
            exit(1);
        }

        // Process data
        printf("Received from client: %s\n", buffer);
        if (strcmp(buffer, "quit") == 0) {
            break;
        }

        // Send data back to client
        for (i = 0; i < strlen(buffer); i++) {
            write(client_socket, &buffer[i], 1);
        }
    }

    // Close socket
    close(client_socket);
    printf("Connection closed.\n");
}

void signal_handler(int signum)
{
    printf("Received signal %d. Exiting...\n", signum);
    exit(0);
}