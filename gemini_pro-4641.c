//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the maximum number of clients that can connect to the server
#define MAX_CLIENTS 10

// Define the port number that the server will listen on
#define PORT_NUMBER 5000

// Create a socket descriptor
int create_socket() {
  int socket_descriptor;

  // Create a socket using the TCP protocol
  socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);

  // Check if the socket was created successfully
  if (socket_descriptor == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  return socket_descriptor;
}

// Bind the socket to a specific IP address and port number
void bind_socket(int socket_descriptor) {
  struct sockaddr_in server_address;

  // Set the server address to the loopback address and the specified port number
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  server_address.sin_port = htons(PORT_NUMBER);

  // Bind the socket to the server address
  if (bind(socket_descriptor, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }
}

// Listen for incoming connections on the socket
void listen_on_socket(int socket_descriptor) {
  // Listen for incoming connections on the socket
  if (listen(socket_descriptor, MAX_CLIENTS) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }
}

// Accept an incoming connection on the socket
int accept_connection(int socket_descriptor) {
  int client_socket_descriptor;
  struct sockaddr_in client_address;
  socklen_t client_address_length;

  // Accept an incoming connection on the socket
  client_socket_descriptor = accept(socket_descriptor, (struct sockaddr *)&client_address, &client_address_length);

  // Check if the connection was accepted successfully
  if (client_socket_descriptor == -1) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  return client_socket_descriptor;
}

// Send a message to a client
void send_message(int client_socket_descriptor, const char *message) {
  // Send the message to the client
  if (send(client_socket_descriptor, message, strlen(message), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }
}

// Receive a message from a client
void receive_message(int client_socket_descriptor, char *buffer) {
  // Receive a message from the client
  if (recv(client_socket_descriptor, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
}

// Close a socket
void close_socket(int socket_descriptor) {
  // Close the socket
  if (close(socket_descriptor) == -1) {
    perror("close");
    exit(EXIT_FAILURE);
  }
}

// Main function
int main(int argc, char *argv[]) {
  int socket_descriptor;
  int client_socket_descriptor;
  char buffer[1024];

  // Create a socket
  socket_descriptor = create_socket();

  // Bind the socket to a specific IP address and port number
  bind_socket(socket_descriptor);

  // Listen for incoming connections on the socket
  listen_on_socket(socket_descriptor);

  while (1) {
    // Accept an incoming connection on the socket
    client_socket_descriptor = accept_connection(socket_descriptor);

    // Send a message to the client
    send_message(client_socket_descriptor, "Hello, world!\n");

    // Receive a message from the client
    receive_message(client_socket_descriptor, buffer);

    // Print the message to the screen
    printf("Received message from client: %s\n", buffer);

    // Close the client socket
    close_socket(client_socket_descriptor);
  }

  // Close the socket
  close_socket(socket_descriptor);

  return 0;
}