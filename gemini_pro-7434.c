//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the maximum size of the request and response buffers
#define MAX_REQUEST_SIZE 4096
#define MAX_RESPONSE_SIZE 8192

// Define the port number that the proxy will listen on
#define PROXY_PORT 8080

// Function to handle client requests
void handle_client(int client_socket) {
  // Read the request from the client
  char request[MAX_REQUEST_SIZE];
  int request_length = recv(client_socket, request, MAX_REQUEST_SIZE, 0);

  // Parse the request to get the target host and port
  char *host_start = strstr(request, "Host: ");
  if (host_start == NULL) {
    // Send a 400 Bad Request response
    char *response = "HTTP/1.1 400 Bad Request\r\n\r\n";
    send(client_socket, response, strlen(response), 0);
    return;
  }
  host_start += strlen("Host: ");
  char *host_end = strchr(host_start, '\r');
  if (host_end == NULL) {
    // Send a 400 Bad Request response
    char *response = "HTTP/1.1 400 Bad Request\r\n\r\n";
    send(client_socket, response, strlen(response), 0);
    return;
  }
  char host[host_end - host_start + 1];
  strncpy(host, host_start, host_end - host_start);
  host[host_end - host_start] = '\0';

  char *port_start = strstr(host, ":");
  if (port_start == NULL) {
    // Use the default port 80
    port_start = "80";
  } else {
    port_start++;
  }
  char *port_end = strchr(port_start, '\r');
  if (port_end == NULL) {
    // Send a 400 Bad Request response
    char *response = "HTTP/1.1 400 Bad Request\r\n\r\n";
    send(client_socket, response, strlen(response), 0);
    return;
  }
  char port[port_end - port_start + 1];
  strncpy(port, port_start, port_end - port_start);
  port[port_end - port_start] = '\0';

  // Create a socket to connect to the target host
  int target_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (target_socket == -1) {
    // Send a 500 Internal Server Error response
    char *response = "HTTP/1.1 500 Internal Server Error\r\n\r\n";
    send(client_socket, response, strlen(response), 0);
    return;
  }

  // Connect to the target host
  struct sockaddr_in target_addr;
  target_addr.sin_family = AF_INET;
  target_addr.sin_port = htons(atoi(port));
  target_addr.sin_addr.s_addr = inet_addr(host);
  if (connect(target_socket, (struct sockaddr *) &target_addr, sizeof(target_addr)) == -1) {
    // Send a 500 Internal Server Error response
    char *response = "HTTP/1.1 500 Internal Server Error\r\n\r\n";
    send(client_socket, response, strlen(response), 0);
    return;
  }

  // Forward the request to the target host
  send(target_socket, request, request_length, 0);

  // Read the response from the target host
  char response[MAX_RESPONSE_SIZE];
  int response_length = recv(target_socket, response, MAX_RESPONSE_SIZE, 0);

  // Forward the response to the client
  send(client_socket, response, response_length, 0);

  // Close the sockets
  close(client_socket);
  close(target_socket);
}

// Main function
int main(int argc, char **argv) {
  // Create a socket to listen for client connections
  int listen_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_socket == -1) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to the proxy port
  struct sockaddr_in listen_addr;
  listen_addr.sin_family = AF_INET;
  listen_addr.sin_port = htons(PROXY_PORT);
  listen_addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(listen_socket, (struct sockaddr *) &listen_addr, sizeof(listen_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for client connections
  if (listen(listen_socket, 5) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept client connections and handle them in a loop
  while (1) {
    int client_socket = accept(listen_socket, NULL, NULL);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Handle the client request in a separate thread
    pthread_t client_thread;
    pthread_create(&client_thread, NULL, (void *) handle_client, (void *) client_socket);
  }

  // Close the listen socket
  close(listen_socket);

  return 0;
}