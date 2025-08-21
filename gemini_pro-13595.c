//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define HTTP_PORT 80

// Function to parse the request line of an HTTP request
int parse_request_line(char *request, char *method, char *path, char *version) {
    // Split the request line into three parts: method, path, and version
    char *space = strchr(request, ' ');
    if (!space) {
        return -1;
    }
    *space = '\0';
    strcpy(method, request);

    space = strchr(space + 1, ' ');
    if (!space) {
        return -1;
    }
    *space = '\0';
    strcpy(path, space + 1);

    space = strchr(space + 1, '\r');
    if (!space) {
        return -1;
    }
    *space = '\0';
    strcpy(version, space + 2);

    return 0;
}

// Function to handle a client connection
void handle_client(int client_socket) {
    // Read the request from the client
    char request[1024];
    int bytes_read = read(client_socket, request, sizeof(request));
    if (bytes_read == 0) {
        // Client closed the connection
        close(client_socket);
        return;
    } else if (bytes_read < 0) {
        // Error reading from client
        perror("read");
        close(client_socket);
        return;
    }

    // Parse the request line
    char method[16];
    char path[256];
    char version[16];
    if (parse_request_line(request, method, path, version) != 0) {
        // Malformed request
        close(client_socket);
        return;
    }

    // Connect to the server
    struct hostent *host = gethostbyname(path);
    if (!host) {
        // Could not resolve hostname
        close(client_socket);
        return;
    }
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(HTTP_PORT);
    server_addr.sin_addr = *((struct in_addr *)host->h_addr);
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        // Could not create socket
        close(client_socket);
        return;
    }
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        // Could not connect to server
        close(server_socket);
        close(client_socket);
        return;
    }

    // Send the request to the server
    if (write(server_socket, request, bytes_read) < 0) {
        // Error writing to server
        perror("write");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Read the response from the server
    char response[1024];
    int bytes_received = read(server_socket, response, sizeof(response));
    if (bytes_received == 0) {
        // Server closed the connection
        close(server_socket);
        close(client_socket);
        return;
    } else if (bytes_received < 0) {
        // Error reading from server
        perror("read");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Send the response to the client
    if (write(client_socket, response, bytes_received) < 0) {
        // Error writing to client
        perror("write");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Close the connections
    close(server_socket);
    close(client_socket);
}

int main(int argc, char *argv[]) {
    // Create a listening socket
    int listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listening_socket < 0) {
        perror("socket");
        return 1;
    }

    // Bind the socket to the loopback interface on port 8080
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(listening_socket, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }

    // Start listening for connections
    if (listen(listening_socket, 5) < 0) {
        perror("listen");
        return 1;
    }

    // Accept connections and handle them
    while (1) {
        int client_socket = accept(listening_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Handle the client connection in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, (void *)handle_client, (void *)client_socket);
        pthread_detach(thread);
    }

    // Close the listening socket
    close(listening_socket);

    return 0;
}