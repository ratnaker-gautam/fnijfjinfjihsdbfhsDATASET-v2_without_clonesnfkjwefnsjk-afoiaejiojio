//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 1234

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server, client;
    char buffer[1024];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((sock = accept(sock, (struct sockaddr *)&client, sizeof(client))) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read the client's message
        read(sock, buffer, 1024);

        // Calculate the sum of the two numbers and send the result back to the client
        int num1 = atoi(buffer);
        int num2 = atoi(buffer + strlen(buffer) / 2);
        int sum = num1 + num2;
        char sum_str[20];
        sprintf(sum_str, "%d", sum);
        send(sock, sum_str, strlen(sum_str), 0);

        // Close the socket
        close(sock);
    }

    return 0;
}