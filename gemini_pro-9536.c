//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0

int main(int argc, char const *argv[])
{
    // Open the dream portal
    int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_descriptor == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind the portal to the ether
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(80);
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(socket_descriptor, (const struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for whispers from the void
    if (listen(socket_descriptor, 10) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    // The eternal loop of dreams and responses
    while (TRUE) {
        struct sockaddr_in client_address;
        socklen_t client_address_length = sizeof(client_address);
        int client_socket_descriptor = accept(socket_descriptor, (struct sockaddr *)&client_address, &client_address_length);

        if (client_socket_descriptor < 0) {
            perror("Accept failed");
            continue;
        }

        // Fetch the ephemeral request
        char request[1024];
        int bytes_received = recv(client_socket_descriptor, request, sizeof(request), 0);

        if (bytes_received < 0) {
            perror("Recv failed");
            close(client_socket_descriptor);
            continue;
        }

        // Parse the ethereal whispers
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *http_version = strtok(NULL, "\n");

        // Craft a reply from the cosmic abyss
        char response[1024];
        sprintf(response,
            "HTTP/1.1 200 OK\n"
            "Content-Type: text/html\n"
            "\n"
            "<h1>Welcome to the Surrealist Web Server</h1>\n"
            "<p>Method: %s</p>\n"
            "<p>Path: %s</p>\n"
            "<p>HTTP Version: %s</p>\n"
            "</body>\n"
            "</html>\n",
            method, path, http_version
        );

        // Whisper the reply into the void
        send(client_socket_descriptor, response, strlen(response), 0);
        close(client_socket_descriptor);
    }

    // Close the portal to infinity
    close(socket_descriptor);

    return 0;
}