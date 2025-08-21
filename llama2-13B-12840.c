//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, conn_sock;
    struct sockaddr_in server, client;
    socklen_t clnt_len = sizeof(client);
    char buffer[256];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set address and port number for the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        conn_sock = accept(sock, (struct sockaddr *)&client, &clnt_len);
        if (conn_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read the client's message
        read(conn_sock, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Perform arithmetic operations on the client's message
        char *num1 = strtok(buffer, " ");
        char *num2 = strtok(NULL, " ");
        char *sum = malloc(256);
        sprintf(sum, "%d + %d = %d", atoi(num1), atoi(num2), atoi(num1) + atoi(num2));

        // Send the result back to the client
        send(conn_sock, sum, strlen(sum), 0);

        // Close the connection
        close(conn_sock);
    }

    return 0;
}