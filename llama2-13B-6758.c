//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock, conn_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr*) &server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept an incoming connection
    conn_sock = accept(sock, (struct sockaddr*) &client, &client_len);
    if (conn_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client IP address %s port %d...\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Sorting algorithm
    int arr[5] = {3, 1, 2, 6, 4};
    int n = sizeof(arr) / sizeof(arr[0]);
    int i, j, min, temp;

    // Send the array to the client
    for (i = 0; i < n; i++) {
        send(conn_sock, &arr[i], sizeof(arr[i]), 0);
    }

    // Receive the sorted array from the client
    for (i = 0; i < n; i++) {
        recv(conn_sock, &arr[i], sizeof(arr[i]), 0);
    }

    // Print the sorted array
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Close the sockets
    close(sock);
    close(conn_sock);

    return 0;
}