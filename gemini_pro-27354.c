//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: post-apocalyptic
// In the desolate ruins of the post-apocalyptic wasteland, a lone survivor named 'Proxy' emerges from the shadows.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define PROXY_PORT 8080
#define MAX_BUF_SIZE 4096

// The 'handle_client' function listens for incoming connections and acts as a proxy for HTTP requests.
void handle_client(int client_sock) {
    char buf[MAX_BUF_SIZE];
    int bytes_read;

    // Receive the HTTP request from the client.
    bytes_read = read(client_sock, buf, MAX_BUF_SIZE);
    if (bytes_read == -1) {
        perror("Error reading from client");
        close(client_sock);
        return;
    }

    // Parse the HTTP request.
    char *method = strtok(buf, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, "\r\n");

    // Create a socket to connect to the remote server.
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("Error creating socket");
        close(client_sock);
        return;
    }

    // Resolve the hostname of the remote server.
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    struct addrinfo *result;
    int status = getaddrinfo(path + 7, "80", &hints, &result);
    if (status != 0) {
        perror("Error resolving hostname");
        close(server_sock);
        close(client_sock);
        return;
    }

    // Connect to the remote server.
    if (connect(server_sock, result->ai_addr, result->ai_addrlen) == -1) {
        perror("Error connecting to server");
        close(server_sock);
        close(client_sock);
        return;
    }

    // Forward the HTTP request to the remote server.
    send(server_sock, buf, bytes_read, 0);

    // Receive the HTTP response from the remote server.
    bytes_read = read(server_sock, buf, MAX_BUF_SIZE);
    if (bytes_read == -1) {
        perror("Error reading from server");
        close(server_sock);
        close(client_sock);
        return;
    }

    // Forward the HTTP response to the client.
    send(client_sock, buf, bytes_read, 0);

    // Close the sockets.
    close(server_sock);
    close(client_sock);
}

int main() {
    // Create a socket for listening to incoming connections.
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == -1) {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to the proxy port.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PROXY_PORT);
    if (bind(listen_sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("Error binding socket");
        close(listen_sock);
        return 1;
    }

    // Listen for incoming connections.
    if (listen(listen_sock, 10) == -1) {
        perror("Error listening on socket");
        close(listen_sock);
        return 1;
    }

    while (1) {
        // Accept an incoming connection.
        int client_sock = accept(listen_sock, NULL, NULL);
        if (client_sock == -1) {
            perror("Error accepting connection");
            continue;
        }

        // Create a child process to handle the client connection.
        int pid = fork();
        if (pid == -1) {
            perror("Error creating child process");
            close(client_sock);
            continue;
        } else if (pid == 0) {
            // Child process.
            handle_client(client_sock);
            exit(0);
        } else {
            // Parent process.
            close(client_sock);
        }
    }

    // Close the listening socket.
    close(listen_sock);

    return 0;
}