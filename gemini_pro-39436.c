//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>

// Proxy settings
#define PROXY_PORT 8080
#define PROXY_HOST "127.0.0.1"

// Request buffer size
#define REQUEST_BUFFER_SIZE 4096

int main() {
  // Create the proxy socket
  int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (proxy_socket == -1) {
    perror("Failed to create proxy socket");
    exit(1);
  }

  // Bind the proxy socket to the proxy address and port
  struct sockaddr_in proxy_address;
  proxy_address.sin_family = AF_INET;
  proxy_address.sin_port = htons(PROXY_PORT);
  proxy_address.sin_addr.s_addr = inet_addr(PROXY_HOST);
  if (bind(proxy_socket, (struct sockaddr *)&proxy_address, sizeof(proxy_address)) == -1) {
    perror("Failed to bind proxy socket");
    exit(1);
  }

  // Listen for incoming connections on the proxy port
  if (listen(proxy_socket, 5) == -1) {
    perror("Failed to listen on proxy socket");
    exit(1);
  }

  // Main loop: accept incoming connections and forward requests to remote servers
  while (1) {
    // Accept an incoming connection
    int client_socket = accept(proxy_socket, NULL, NULL);
    if (client_socket == -1) {
      perror("Failed to accept client connection");
      continue;
    }

    // Read the request from the client
    char request_buffer[REQUEST_BUFFER_SIZE];
    int request_length = recv(client_socket, request_buffer, REQUEST_BUFFER_SIZE, 0);
    if (request_length == -1) {
      perror("Failed to receive client request");
      close(client_socket);
      continue;
    }

    // Parse the request to get the target host and port
    char *host_start = strstr(request_buffer, "Host: ");
    if (host_start == NULL) {
      printf("Invalid request: no Host header\n");
      close(client_socket);
      continue;
    }
    char *host_end = strchr(host_start, '\n');
    if (host_end == NULL) {
      printf("Invalid request: no Host header newline\n");
      close(client_socket);
      continue;
    }
    char *host = malloc(host_end - host_start);
    strncpy(host, host_start + 6, host_end - host_start - 6);

    char *port_start = strstr(request_buffer, "Port: ");
    if (port_start == NULL) {
      printf("Invalid request: no Port header\n");
      close(client_socket);
      continue;
    }
    char *port_end = strchr(port_start, '\n');
    if (port_end == NULL) {
      printf("Invalid request: no Port header newline\n");
      close(client_socket);
      continue;
    }
    char *port = malloc(port_end - port_start);
    strncpy(port, port_start + 6, port_end - port_start - 6);

    // Connect to the remote server
    int remote_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (remote_socket == -1) {
      perror("Failed to create remote socket");
      close(client_socket);
      continue;
    }

    struct sockaddr_in remote_address;
    remote_address.sin_family = AF_INET;
    remote_address.sin_port = htons(atoi(port));
    remote_address.sin_addr.s_addr = inet_addr(host);
    if (connect(remote_socket, (struct sockaddr *)&remote_address, sizeof(remote_address)) == -1) {
      perror("Failed to connect to remote server");
      close(client_socket);
      close(remote_socket);
      continue;
    }

    // Forward the request to the remote server
    if (send(remote_socket, request_buffer, request_length, 0) == -1) {
      perror("Failed to send request to remote server");
      close(client_socket);
      close(remote_socket);
      continue;
    }

    // Receive the response from the remote server
    char response_buffer[REQUEST_BUFFER_SIZE];
    int response_length = recv(remote_socket, response_buffer, REQUEST_BUFFER_SIZE, 0);
    if (response_length == -1) {
      perror("Failed to receive response from remote server");
      close(client_socket);
      close(remote_socket);
      continue;
    }

    // Forward the response to the client
    if (send(client_socket, response_buffer, response_length, 0) == -1) {
      perror("Failed to send response to client");
      close(client_socket);
      close(remote_socket);
      continue;
    }

    // Close the client and remote sockets
    close(client_socket);
    close(remote_socket);
  }

  // Close the proxy socket
  close(proxy_socket);

  return 0;
}