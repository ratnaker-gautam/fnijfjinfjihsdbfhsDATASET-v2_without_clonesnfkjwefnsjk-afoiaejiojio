//LLAMA2-13B DATASET v1.0 Category: Image Classification system ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/wait.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock_client, sock_server, len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[256];

    // Create the socket
    sock_client = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_client < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server socket
    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock_server, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock_server, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((sock_client = accept(sock_server, (struct sockaddr *)&client_addr, (socklen_t*)&len)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Receive data from the client
        recv(sock_client, buffer, 256, 0);

        // Send the image to the distributed classifier
        int num_workers = 5;
        struct worker_struct {
            int sock;
            char image_path[256];
        } workers[num_workers];

        for (int i = 0; i < num_workers; i++) {
            workers[i].sock = socket(AF_INET, SOCK_STREAM, 0);
            if (workers[i].sock < 0) {
                perror("socket creation failed");
                exit(EXIT_FAILURE);
            }

            workers[i].image_path[0] = '\0';
        }

        for (int i = 0; i < num_workers; i++) {
            send(sock_client, workers[i].image_path, 256, 0);
            recv(workers[i].sock, buffer, 256, 0);
            printf("Worker %d: %s\n", i, buffer);
        }

        // Close the client socket
        close(sock_client);
    }

    return 0;
}