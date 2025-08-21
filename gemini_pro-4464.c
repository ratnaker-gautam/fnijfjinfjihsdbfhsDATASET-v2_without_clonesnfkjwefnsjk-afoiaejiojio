//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CONNECTIONS 10

struct client_data {
    int sockfd;
    struct sockaddr_in addr;
};

void *handle_client(void *arg) {
    struct client_data *client = (struct client_data *)arg;

    // Read data from client
    char buffer[1024];
    int nbytes = read(client->sockfd, buffer, sizeof(buffer));

    if (nbytes == 0) {
        // Client has disconnected
        printf("Client disconnected\n");
        close(client->sockfd);
        free(client);
        return NULL;
    } else if (nbytes < 0) {
        perror("Error reading from client");
        close(client->sockfd);
        free(client);
        return NULL;
    }

    // Process data from client
    printf("Received %d bytes from client: %s\n", nbytes, buffer);

    // Write data back to client
    char response[] = "Hello from server";
    nbytes = write(client->sockfd, response, strlen(response));

    if (nbytes < 0) {
        perror("Error writing to client");
        close(client->sockfd);
        free(client);
        return NULL;
    }

    // Close client connection
    close(client->sockfd);
    free(client);
    return NULL;
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    pthread_t tid;
    struct client_data *client;

    // Create server socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Bind server socket to address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket to address");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CONNECTIONS) == -1) {
        perror("Error listening for incoming connections");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Server listening on port %d\n", PORT);

    // Accept incoming connections in a loop
    while (1) {
        socklen_t client_addr_len = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (newsockfd == -1) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Create a new client thread
        client = malloc(sizeof(struct client_data));
        if (client == NULL) {
            perror("Error allocating memory for client data");
            close(newsockfd);
            continue;
        }
        client->sockfd = newsockfd;
        client->addr = client_addr;
        if (pthread_create(&tid, NULL, handle_client, (void *)client) != 0) {
            perror("Error creating client thread");
            close(newsockfd);
            free(client);
            continue;
        }
    }

    // Close server socket
    close(sockfd);

    return EXIT_SUCCESS;
}