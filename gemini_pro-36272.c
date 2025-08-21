//GEMINI-pro DATASET v1.0 Category: Networking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Forward declarations
void handle_client(int, struct sockaddr_in*);
void welcome_message(int);

int main() {
  // Socket creation
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Socket creation failed.");
    exit(EXIT_FAILURE);
  }

  // Socket options
  int opt = 1;
  if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) == -1) {
    perror("Socket options failed.");
    exit(EXIT_FAILURE);
  }

  // Server address
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Bind
  if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
    perror("Bind failed.");
    exit(EXIT_FAILURE);
  }

  // Listen
  if (listen(server_socket, 5) == -1) {
    perror("Listen failed.");
    exit(EXIT_FAILURE);
  }

  printf("Server is listening on port 8080.\n");

  // Client handling
  int client_socket;
  struct sockaddr_in client_address;
  socklen_t client_address_len = sizeof(client_address);
  while (1) {
    printf("Waiting for client connections...\n");

    // Accept
    client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_address_len);
    if (client_socket == -1) {
      perror("Accept failed.");
      continue;
    }

    printf("Client connected from %s:%d.\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

    // Handle client
    handle_client(client_socket, &client_address);
  }

  // Close server socket
  close(server_socket);

  return 0;
}

void handle_client(int client_socket, struct sockaddr_in* client_address) {
  // Welcome message
  welcome_message(client_socket);

  // Client-side message handling
  char buffer[1024];
  int recv_len;
  while ((recv_len = recv(client_socket, buffer, sizeof(buffer) - 1, 0)) > 0) {
    buffer[recv_len] = '\0';
    printf("Client: %s\n", buffer);

    // Server-side message handling
    char response[1024];
    snprintf(response, sizeof(response), "Server: %s", buffer);
    send(client_socket, response, strlen(response), 0);
  }

  if (recv_len == -1) {
    perror("Receive failed.");
  }

  // Close client socket
  close(client_socket);
}

void welcome_message(int client_socket) {
  char message[] = "Welcome to the visionary networking server!\n";
  send(client_socket, message, strlen(message), 0);
}