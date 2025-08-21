//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_DATA_LEN 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_DATA_LEN];
    int num_clients = 0;
    int *data, *sorted_data;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read the data from the client
        read(client_sock, buffer, MAX_DATA_LEN);
        num_clients++;

        // Distributed bubble sort the data
        distributed_bubble_sort(client_sock, buffer, num_clients);

        // Send the sorted data back to the client
        send(client_sock, buffer, MAX_DATA_LEN, 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}

void distributed_bubble_sort(int sock, char *buffer, int num_clients) {
    int i, j, k, temp;
    int *data = (int *)buffer;
    int sorted_data[num_clients];

    // Initialize the sorted array
    for (i = 0; i < num_clients; i++) {
        sorted_data[i] = data[i];
    }

    // Distributed bubble sort
    for (i = 0; i < num_clients - 1; i++) {
        for (j = 0; j < num_clients - i - 1; j++) {
            for (k = j + 1; k < num_clients; k++) {
                if (sorted_data[j] > sorted_data[k]) {
                    temp = sorted_data[j];
                    sorted_data[j] = sorted_data[k];
                    sorted_data[k] = temp;
                }
            }
        }
    }

    // Send the sorted data back to the client
    for (i = 0; i < num_clients; i++) {
        send(sock, &sorted_data[i], sizeof(int), 0);
    }
}