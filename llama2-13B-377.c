//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define constants and variables
const int PORT = 8080; // Port number for server
const int MAX_CLIENTS = 5; // Maximum number of clients allowed
const char *HOST = "127.0.0.1"; // Host address for server
const char *MESSAGE = "Hello, world!"; // Message to be sent to clients

// Function to create a socket
int create_socket() {
  int sock;
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }
  return sock;
}

// Function to bind a socket to a port
int bind_socket(int sock, int port) {
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  inet_pton(AF_INET, HOST, &server_addr.sin_addr);
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }
  return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
  if (listen(sock, MAX_CLIENTS) < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }
  return sock;
}

// Function to accept an incoming connection
int accept_connection(int sock) {
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
  if (client_sock < 0) {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }
  return client_sock;
}

// Function to send a message to all connected clients
void send_message_all(int sock, const char *message) {
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  int client_sock;

  // Loop through all connected clients
  for (int i = 0; i < MAX_CLIENTS; i++) {
    // Accept the next incoming connection
    client_sock = accept_connection(sock);

    // Send the message to the client
    send(client_sock, message, strlen(message), 0);

    // Close the connection
    close(client_sock);
  }
}

int main() {
  // Create a socket
  int sock = create_socket();

  // Bind the socket to a port
  int port = bind_socket(sock, PORT);

  // Listen for incoming connections
  listen_socket(port);

  // Accept an incoming connection
  int client_sock = accept_connection(sock);

  // Send a message to all connected clients
  send_message_all(client_sock, MESSAGE);

  // Close the socket
  close(sock);

  return 0;
}