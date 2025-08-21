//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 100
#define MAX_MESSAGE_LENGTH 1024

// Client data structure
typedef struct {
  int socket;
  char name[MAX_MESSAGE_LENGTH];
} Client;

// Server data structure
typedef struct {
  int socket;
  struct sockaddr_in address;
  pthread_t thread;
  Client clients[MAX_CLIENTS];
  int num_clients;
} Server;

// Function to send a message to all clients
void broadcast_message(Server *server, char *message) {
  for (int i = 0; i < server->num_clients; i++) {
    if (send(server->clients[i].socket, message, strlen(message), 0) == -1) {
      perror("Error sending message");
    }
  }
}

// Function to handle a new client connection
void *handle_client(void *arg) {
  Server *server = (Server *)arg;
  Client *client = &server->clients[server->num_clients];
  char buffer[MAX_MESSAGE_LENGTH];

  // Receive the client's name
  if (recv(client->socket, client->name, MAX_MESSAGE_LENGTH, 0) == -1) {
    perror("Error receiving client name");
    return NULL;
  }

  // Send a welcome message to the client
  sprintf(buffer, "Welcome to the chat server, %s!", client->name);
  if (send(client->socket, buffer, strlen(buffer), 0) == -1) {
    perror("Error sending welcome message");
    return NULL;
  }

  // Broadcast the new client's arrival
  sprintf(buffer, "%s has joined the chat!", client->name);
  broadcast_message(server, buffer);

  // Loop until the client disconnects
  while (1) {
    // Receive a message from the client
    if (recv(client->socket, buffer, MAX_MESSAGE_LENGTH, 0) == -1) {
      perror("Error receiving message");
      break;
    }

    // If the message is empty, the client has disconnected
    if (strcmp(buffer, "") == 0) {
      break;
    }

    // Otherwise, broadcast the message
    sprintf(buffer, "%s: %s", client->name, buffer);
    broadcast_message(server, buffer);
  }

  // Close the client's socket
  close(client->socket);

  // Remove the client from the list of clients
  for (int i = 0; i < server->num_clients; i++) {
    if (server->clients[i].socket == client->socket) {
      for (int j = i + 1; j < server->num_clients; j++) {
        server->clients[j - 1] = server->clients[j];
      }
      server->num_clients--;
      break;
    }
  }

  // Broadcast the client's departure
  sprintf(buffer, "%s has left the chat!", client->name);
  broadcast_message(server, buffer);

  return NULL;
}

// Function to start the server
void start_server(char *port) {
  Server server;

  // Create a socket
  if ((server.socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("Error creating socket");
    exit(1);
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(server.socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
    perror("Error setting socket options");
    exit(1);
  }

  // Bind the socket to the specified port
  server.address.sin_family = AF_INET;
  server.address.sin_addr.s_addr = INADDR_ANY;
  server.address.sin_port = htons(atoi(port));
  if (bind(server.socket, (struct sockaddr *)&server.address, sizeof(server.address)) == -1) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server.socket, MAX_CLIENTS) == -1) {
    perror("Error listening for connections");
    exit(1);
  }

  // Accept incoming connections and handle them in separate threads
  while (1) {
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);
    int client_socket = accept(server.socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket == -1) {
      perror("Error accepting connection");
      continue;
    }

    // Create a new client thread
    if (pthread_create(&server.thread, NULL, handle_client, (void *)&server) != 0) {
      perror("Error creating client thread");
      close(client_socket);
      continue;
    }

    // Add the client to the list of clients
    server.clients[server.num_clients].socket = client_socket;
    server.num_clients++;
  }

  // Close the server socket
  close(server.socket);
}

// Main function
int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <port>\n", argv[0]);
    return 1;
  }

  start_server(argv[1]);

  return 0;
}