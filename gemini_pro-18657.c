//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10

typedef struct {
  int socket;
  struct sockaddr_in addr;
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;

void handle_client(client_t *client) {
  char buffer[1024];
  int bytes_received;

  while ((bytes_received = recv(client->socket, buffer, sizeof(buffer), 0)) > 0) {
    // Process the request
    char *request = strtok(buffer, "\r\n");
    printf("Received request: %s\n", request);

    // Send a response
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, fair maiden!\n";
    send(client->socket, response, strlen(response), 0);
  }

  // Close the connection
  close(client->socket);
}

int main() {
  // Create a socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket() failed");
    return 1;
  }

  // Set up the server address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(8080);

  // Bind the socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind() failed");
    return 1;
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("listen() failed");
    return 1;
  }

  printf("Server is listening on port 8080...\n");

  // Main loop
  while (1) {
    // Accept a new connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
    if (new_socket == -1) {
      perror("accept() failed");
      continue;
    }

    // Add the new client to the list of clients
    clients[num_clients].socket = new_socket;
    clients[num_clients].addr = client_addr;
    num_clients++;

    // Handle the new client in a separate thread
    pthread_t thread;
    pthread_create(&thread, NULL, (void *(*)(void *))handle_client, &clients[num_clients - 1]);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}