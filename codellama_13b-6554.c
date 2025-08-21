//Code Llama-13B DATASET v1.0 Category: Networking ; Style: accurate
/* C Networking Example Program */
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sock, new_sock;
    char buffer[1024];
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);

    /* Create a socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    /* Initialize the server address */
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    /* Bind the socket to the server address */
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind() failed");
        return 1;
    }

    /* Listen for incoming connections */
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        return 1;
    }

    printf("Server listening on port 8080\n");

    while (1) {
        /* Accept an incoming connection */
        new_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (new_sock < 0) {
            perror("accept() failed");
            return 1;
        }

        printf("New client connected\n");

        /* Receive data from the client */
        recv(new_sock, buffer, 1024, 0);
        printf("Received message from client: %s\n", buffer);

        /* Send a response to the client */
        strcpy(buffer, "Hello, client!");
        send(new_sock, buffer, strlen(buffer), 0);

        /* Close the connection */
        close(new_sock);
    }

    return 0;
}