//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define MAX_PACKET_SIZE 8192
#define SERVER_PORT 8080

int main() {
    // Initialize the proxy server socket
    int proxy_server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_server_socket == -1) {
        fprintf(stderr, "Failed to create proxy server socket\n");
        exit(1);
    }

    // Set up the proxy server address and port
    struct sockaddr_in proxy_server_address;
    proxy_server_address.sin_family = AF_INET;
    proxy_server_address.sin_addr.s_addr = INADDR_ANY;
    proxy_server_address.sin_port = htons(SERVER_PORT);

    // Bind the proxy server socket
    if (bind(proxy_server_socket, (struct sockaddr *)&proxy_server_address, sizeof(proxy_server_address)) < 0) {
        fprintf(stderr, "Failed to bind proxy server socket\n");
        exit(1);
    }

    // Set up the listening socket
    if (listen(proxy_server_socket, 5) < 0) {
        fprintf(stderr, "Failed to listen on proxy server socket\n");
        exit(1);
    }

    // Initialize the client socket
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        fprintf(stderr, "Failed to create client socket\n");
        exit(1);
    }

    // Set up the client address and port
    struct sockaddr_in client_address;
    client_address.sin_family = AF_INET;
    client_address.sin_addr.s_addr = inet_addr("127.0.0.1");
    client_address.sin_port = htons(8080);

    // Connect the client socket to the proxy server socket
    if (connect(client_socket, (struct sockaddr *)&client_address, sizeof(client_address)) < 0) {
        fprintf(stderr, "Failed to connect client socket to proxy server socket\n");
        exit(1);
    }

    // Set up the request buffer
    char request_buffer[MAX_PACKET_SIZE];
    int request_buffer_size = sizeof(request_buffer);

    // Receive the client request
    while (1) {
        int received_bytes = recv(proxy_server_socket, request_buffer, request_buffer_size, 0);
        if (received_bytes <= 0) {
            fprintf(stderr, "Failed to receive client request\n");
            exit(1);
        }

        // Replace the proxy server address and port in the request
        char* request_url = strstr(request_buffer, "Host:");
        if (request_url == NULL) {
            fprintf(stderr, "Failed to find Host: header in client request\n");
            exit(1);
        }
        request_url += strlen("Host: ");
        strcpy(request_url, "Host: proxy-server.com:8080");

        // Send the request to the proxy server
        int sent_bytes = send(client_socket, request_buffer, request_buffer_size, 0);
        if (sent_bytes <= 0) {
            fprintf(stderr, "Failed to send client request to proxy server\n");
            exit(1);
        }

        // Receive the proxy server response
        request_buffer_size = sizeof(request_buffer);
        received_bytes = recv(client_socket, request_buffer, request_buffer_size, 0);
        if (received_bytes <= 0) {
            fprintf(stderr, "Failed to receive proxy server response\n");
            exit(1);
        }

        // Send the proxy server response to the client
        sent_bytes = send(proxy_server_socket, request_buffer, request_buffer_size, 0);
        if (sent_bytes <= 0) {
            fprintf(stderr, "Failed to send proxy server response to client\n");
            exit(1);
        }
    }

    return 0;
}