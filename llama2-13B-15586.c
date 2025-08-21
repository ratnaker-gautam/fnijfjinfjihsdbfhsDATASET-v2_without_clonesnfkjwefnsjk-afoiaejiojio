//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
    int sock1, sock2, sock3;
    struct sockaddr_in server, client1, client2;
    char buffer[1024];
    int bytes_sent, bytes_received;

    // Create socket
    sock1 = socket(AF_INET, SOCK_STREAM, 0);
    if (sock1 < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sock1, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock1, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Create client sockets
    sock2 = socket(AF_INET, SOCK_STREAM, 0);
    if (sock2 < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    client1.sin_family = AF_INET;
    client1.sin_addr.s_addr = INADDR_ANY;
    client1.sin_port = htons(PORT);

    if (connect(sock2, (struct sockaddr *)&client1, sizeof(client1)) < 0) {
        perror("connecting failed");
        exit(EXIT_FAILURE);
    }

    printf("Client 1 connected...\n");

    // Distributed sorting
    char *array = "hello world";
    int n = strlen(array);
    int i, j, k;

    for (i = 0; i < n; i++) {
        // Send the current element to client 2
        bytes_sent = send(sock2, array + i, 1, 0);
        if (bytes_sent < 1) {
            perror("sending failed");
            exit(EXIT_FAILURE);
        }

        // Receive the next element from client 2
        bytes_received = recv(sock3, buffer, 1, 0);
        if (bytes_received < 1) {
            perror("receiving failed");
            exit(EXIT_FAILURE);
        }

        // If the received element is smaller than the current element,
        // swap the two elements
        if (buffer[0] < array[i]) {
            swap(array + i, buffer);
        }
    }

    // Close sockets
    close(sock1);
    close(sock2);
    close(sock3);

    return 0;
}

void swap(char *a, char *b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}