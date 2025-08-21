//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

// Define the maximum number of clients that can be connected to the server
#define MAX_CLIENTS 10

// Define the maximum size of the message that can be sent to a client
#define MAX_MESSAGE_SIZE 1024

// Define the port number that the server will listen on
#define PORT 5000

// Create a new socket for the server
int create_server_socket() {
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Error creating server socket");
    exit(1);
  }
  return server_socket;
}

// Bind the server socket to the specified port
void bind_server_socket(int server_socket, int port) {
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(port);
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("Error binding server socket to port");
    exit(1);
  }
}

// Listen for incoming connections on the server socket
void listen_for_connections(int server_socket) {
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("Error listening for connections on server socket");
    exit(1);
  }
}

// Accept an incoming connection from a client
int accept_connection(int server_socket) {
  struct sockaddr_in client_address;
  socklen_t client_address_size = sizeof(client_address);
  int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_size);
  if (client_socket == -1) {
    perror("Error accepting connection from client");
    exit(1);
  }
  return client_socket;
}

// Send a message to a client
void send_message_to_client(int client_socket, char *message) {
  if (send(client_socket, message, strlen(message), 0) == -1) {
    perror("Error sending message to client");
    exit(1);
  }
}

// Receive a message from a client
void receive_message_from_client(int client_socket, char *message) {
  if (recv(client_socket, message, MAX_MESSAGE_SIZE, 0) == -1) {
    perror("Error receiving message from client");
    exit(1);
  }
}

// Close a connection to a client
void close_connection_to_client(int client_socket) {
  if (close(client_socket) == -1) {
    perror("Error closing connection to client");
    exit(1);
  }
}

// Main function
int main() {
  // Create a new server socket
  int server_socket = create_server_socket();

  // Bind the server socket to the specified port
  bind_server_socket(server_socket, PORT);

  // Listen for incoming connections on the server socket
  listen_for_connections(server_socket);

  // Accept incoming connections from clients
  int client_sockets[MAX_CLIENTS];
  int num_clients = 0;
  while (num_clients < MAX_CLIENTS) {
    client_sockets[num_clients] = accept_connection(server_socket);
    num_clients++;
  }

  // Send messages to the clients
  char message[MAX_MESSAGE_SIZE];
  while (1) {
    printf("Enter a message to send to the clients: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);
    for (int i = 0; i < num_clients; i++) {
      send_message_to_client(client_sockets[i], message);
    }
  }

  // Receive messages from the clients
  char client_message[MAX_MESSAGE_SIZE];
  while (1) {
    for (int i = 0; i < num_clients; i++) {
      receive_message_from_client(client_sockets[i], client_message);
      printf("Received message from client %d: %s", i, client_message);
    }
  }

  // Close the connections to the clients
  for (int i = 0; i < num_clients; i++) {
    close_connection_to_client(client_sockets[i]);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}