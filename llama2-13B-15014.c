//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, cli_sock;
    struct sockaddr_in server, cli_server;
    socklen_t cli_len = sizeof(cli_server);
    char buffer[BUFFER_SIZE];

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

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        cli_sock = accept(sock, (struct sockaddr *)&cli_server, &cli_len);
        if (cli_sock < 0) {
            perror("Accept failed");
            continue;
        }

        // Spell check the input from the client
        printf("Client sent: %s\n", buffer);
        if (strstr(buffer, "spell") != NULL) {
            printf("Correct spelling is: %s\n", "spell");
        } else if (strstr(buffer, "sorry") != NULL) {
            printf("Incorrect spelling is: %s\n", "sorry");
        } else {
            printf("No spelling error found\n");
        }

        // Send the response back to the client
        send(cli_sock, "Hello, client!", 13, 0);

        // Close the client socket
        close(cli_sock);
    }

    return 0;
}