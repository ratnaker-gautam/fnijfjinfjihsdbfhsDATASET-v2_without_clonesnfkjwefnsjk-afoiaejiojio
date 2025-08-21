//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: multi-threaded
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the function for the client thread
void *client_thread(void *arg) {
    char *server_ip = (char *)arg;
    char *server_port = "8080";
    int client_socket;
    struct sockaddr_in server_addr;

    // Create a socket and connect to the server
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(server_port));
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);
    connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Send a message to the server
    char message[] = "Hello, Server!";
    send(client_socket, message, strlen(message), 0);

    // Receive a response from the server
    char response[1024];
    recv(client_socket, response, sizeof(response), 0);
    printf("Received response: %s\n", response);

    // Close the socket
    close(client_socket);

    return NULL;
}

// Define the main function
int main() {
    int num_clients = 3;
    pthread_t client_threads[num_clients];

    // Create the server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(atoi("8080"));
    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 5);

    // Create the client threads
    for (int i = 0; i < num_clients; i++) {
        char *server_ip = "127.0.0.1";
        pthread_create(&client_threads[i], NULL, client_thread, (void *)server_ip);
    }

    // Wait for the client threads to finish
    for (int i = 0; i < num_clients; i++) {
        pthread_join(client_threads[i], NULL);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}