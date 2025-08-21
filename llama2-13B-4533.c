//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

struct point {
    int x;
    int y;
};

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    char buffer[256];
    struct point p1, p2;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client, (socklen_t*)&client.sin_addr)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the client's message
        read(client_sock, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Parse the client's message
        sscanf(buffer, "%d%d", &p1.x, &p1.y);
        sscanf(buffer, "%d%d", &p2.x, &p2.y);

        // Calculate the distance between the two points
        int distance = sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));

        // Send the distance back to the client
        char distance_str[32];
        sprintf(distance_str, "%d", distance);
        send(client_sock, distance_str, strlen(distance_str), 0);

        // Close the client socket
        close(client_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}