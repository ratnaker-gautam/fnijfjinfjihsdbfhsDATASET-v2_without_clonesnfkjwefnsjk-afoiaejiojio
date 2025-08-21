//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

// The whimsical HTTP Proxy
void whimsical_proxy(int client_socket) {
    char buffer[BUFFER_SIZE];
    char method[10], url[ BUFFER_SIZE ], http_version[10];
    
    // Listen to the world outside
    read(client_socket, buffer, sizeof(buffer) - 1);
    sscanf(buffer, "%s %s %s", method, url, http_version);

    printf("📡 Whimsical Proxy hears a request! Method: %s, URL: %s\n", method, url);

    // Removing "http://" for URL processing
    char *url_without_http;
    if (strstr(url, "http://")) {
        url_without_http = url + 7; 
    } else {
        url_without_http = url;
    }

    // Finding the position of the port and path
    char *port_position = strchr(url_without_http, ':');
    char *path_position = strchr(url_without_http, '/');
    
    // Assigning defaults
    char *hostname, *path;
    int port = 80;

    if (port_position && (path_position == NULL || port_position < path_position)) {
        hostname = strndup(url_without_http, port_position - url_without_http);
        port = atoi(port_position + 1);
        path = path_position ? strdup(path_position) : "/";
    } else {
        hostname = strndup(url_without_http, path_position ? path_position - url_without_http : strlen(url_without_http));
        path = path_position ? strdup(path_position) : "/";
    }

    printf("🧭 Whimsical Proxy is heading to %s on port %d with path %s\n", hostname, port, path);
    
    // Setting up the connection to the destination server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(hostname); 

    // Connecting to the server
    if (connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("🌪️ Whimsical Proxy suffers a storm: Unable to connect");
        free(hostname);
        free(path);
        close(client_socket);
        return;
    }

    // Sending the request to the actual server
    char request[BUFFER_SIZE];
    snprintf(request, sizeof(request), "%s %s %s\r\nHost: %s\r\nConnection: close\r\n\r\n", method, path, http_version, hostname);
    send(server_socket, request, strlen(request), 0);
    printf("👣 Whimsical Proxy sent a request to the world!\n");

    // Receiving response from the server and forwarding it back to the client
    while (1) {
        int bytes_received = recv(server_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            break; // Exit if there's no more data
        }

        buffer[bytes_received] = '\0'; // Null-terminate the buffer
        send(client_socket, buffer, bytes_received, 0);
        printf("🎉 Whimsical Proxy is happily forwarding data back!\n");
    }

    // Letting go of the connection
    printf("🌈 Whimsical Proxy is done with its journey!\n");
    free(hostname);
    free(path);
    close(server_socket);
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_length = sizeof(client_addr);

    // Creating a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("🌧️ Whimsical Proxy can't make a socket");
        return 1;
    }

    // Configuring the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket to port
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("💔 Whimsical Proxy is abandoned: Bind failed");
        close(server_socket);
        return 1;
    }

    // Listening for connections
    if (listen(server_socket, 3) < 0) {
        perror("🚥 Whimsical Proxy can't listen");
        close(server_socket);
        return 1;
    }

    printf("🐾 Whimsical Proxy is listening on port %d...\n", PORT);
    
    // The journey begins
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_length);
        if (client_socket < 0) {
            perror("⚠️ Whimsical Proxy failed to accept a connection");
            continue; // Move on to the next request
        }

        // A brave new request comes in!
        whimsical_proxy(client_socket);
    }

    close(server_socket); // Cleaning up
    return 0;
}