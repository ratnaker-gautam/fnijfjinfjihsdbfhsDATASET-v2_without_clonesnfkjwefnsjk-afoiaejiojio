//GEMINI-pro DATASET v1.0 Category: Browser Plugin ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10

// Server
int server_socket;

// Array of client sockets
int client_sockets[MAX_CLIENTS];

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void handle_client(int client_socket) {
  char buffer[256];
  while (1) {
    // Receive message from client
    recv(client_socket, buffer, sizeof(buffer), 0);

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Broadcast message to all other clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (client_sockets[i] != client_socket && client_sockets[i] != -1) {
        send(client_sockets[i], buffer, sizeof(buffer), 0);
      }
    }

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);
  }
}

int main() {
  // Create server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Error creating server socket");
    exit(EXIT_FAILURE);
  }

  // Set up server address
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Bind server socket to address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("Error binding server socket to address");
    exit(EXIT_FAILURE);
  }

  // Listen for client connections
  if (listen(server_socket, MAX_CLIENTS) < 0) {
    perror("Error listening for client connections");
    exit(EXIT_FAILURE);
  }

  // Accept client connections in a loop
  int client_socket;
  while (1) {
    // Accept client connection
    client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Find an empty slot for the client socket
    int empty_slot = -1;
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (client_sockets[i] == -1) {
        empty_slot = i;
        break;
      }
    }

    // If there is no empty slot, close the client socket
    if (empty_slot == -1) {
      close(client_socket);
      continue;
    }

    // Add client socket to the array
    client_sockets[empty_slot] = client_socket;

    // Create a new thread to handle the client
    pthread_t thread;
    pthread_create(&thread, NULL, (void *)handle_client, (void *)client_socket);
  }

  // Close server socket
  close(server_socket);

  return 0;
}