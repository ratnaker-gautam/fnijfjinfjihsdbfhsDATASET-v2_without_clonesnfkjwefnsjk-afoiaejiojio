//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_BUFFER 1024

// Function to handle client connections
void handle_client(int client_socket) {
  char buffer[MAX_BUFFER];

  // Read the client's message
  int bytes_received = recv(client_socket, buffer, MAX_BUFFER, 0);
  if (bytes_received < 0) {
    perror("Error receiving message from client");
    close(client_socket);
    return;
  }

  // Print the client's message
  printf("Client: %s\n", buffer);

  // Send a message back to the client
  strcpy(buffer, "Hello from the server!");
  int bytes_sent = send(client_socket, buffer, strlen(buffer), 0);
  if (bytes_sent < 0) {
    perror("Error sending message to client");
    close(client_socket);
    return;
  }

  // Close the client socket
  close(client_socket);
}

int main() {
  int server_socket, client_socket;
  struct sockaddr_in server_address, client_address;
  int addrlen = sizeof(struct sockaddr_in);

  // Create the server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Error creating server socket");
    exit(1);
  }

  // Set the server address
  memset(&server_address, 0, sizeof(struct sockaddr_in));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = htonl(INADDR_ANY);
  server_address.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_address, addrlen) < 0) {
    perror("Error binding socket to address");
    close(server_socket);
    exit(1);
  }

  // Listen for client connections
  if (listen(server_socket, MAX_CLIENTS) < 0) {
    perror("Error listening for client connections");
    close(server_socket);
    exit(1);
  }

  // Accept client connections
  while (1) {
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addrlen);
    if (client_socket < 0) {
      perror("Error accepting client connection");
      continue;
    }

    pid_t pid = fork();
    if (pid < 0) {
      perror("Error creating child process");
      close(client_socket);
      continue;
    } else if (pid == 0) {
      handle_client(client_socket);
      exit(0);
    }

    close(client_socket);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}