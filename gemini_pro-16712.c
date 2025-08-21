//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <signal.h>

#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

// Global variables
int server_socket;
int client_sockets[MAX_CONNECTIONS];
int num_clients = 0;
struct sockaddr_in server_addr, client_addr;

// Function to handle client connections
void handle_client(int client_socket) {
  char buffer[BUFFER_SIZE];
  int bytes_received;

  // Receive data from the client
  bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
  if (bytes_received < 0) {
    perror("recv");
    close(client_socket);
    return;
  }

  // Check if the client has closed the connection
  if (bytes_received == 0) {
    printf("Client has closed the connection\n");
    close(client_socket);
    return;
  }

  // Print the data received from the client
  printf("Received data from the client: %s\n", buffer);

  // Send a response to the client
  char response[] = "Hello world!";
  int bytes_sent = send(client_socket, response, strlen(response), 0);
  if (bytes_sent < 0) {
    perror("send");
    close(client_socket);
    return;
  }

  // Close the client socket
  close(client_socket);
}

// Function to handle signals
void handle_signal(int signum) {
  // Check if the signal is SIGINT (Ctrl+C)
  if (signum == SIGINT) {
    printf("Received SIGINT. Exiting...\n");
    close(server_socket);
    exit(0);
  }
}

int main() {
  // Register the signal handler for SIGINT
  signal(SIGINT, handle_signal);

  // Create the server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("socket");
    exit(1);
  }

  // Set the server address and port
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  // Bind the server socket to the address and port
  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    close(server_socket);
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CONNECTIONS) < 0) {
    perror("listen");
    close(server_socket);
    exit(1);
  }

  printf("Server is listening on port 8080\n");

  // Accept incoming connections
  while (1) {
    int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr);
    if (client_socket < 0) {
      perror("accept");
      continue;
    }

    // Check if the maximum number of clients has been reached
    if (num_clients >= MAX_CONNECTIONS) {
      printf("Maximum number of clients reached. Dropping connection\n");
      close(client_socket);
      continue;
    }

    // Add the client socket to the array of client sockets
    client_sockets[num_clients] = client_socket;
    num_clients++;

    // Handle the client connection in a separate thread
    pthread_t thread;
    pthread_create(&thread, NULL, (void *)handle_client, (void *)client_socket);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}