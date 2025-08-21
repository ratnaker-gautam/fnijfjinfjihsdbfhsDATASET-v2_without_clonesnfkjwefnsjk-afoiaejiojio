//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 1024

// Let's create a simple error-handling function!
void error(char *message) {
  perror(message);
  exit(1);
}

int main() {
  // Step 1: Creating a socket for the server
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) error("Server socket creation failed!");

  // Step 2: Setting up the server address and port
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(8080);  // Yay! Listening on port 8080

  // Step 3: Binding the socket to the server address
  if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) error("Binding failed!");

  // Step 4: Listening for incoming client connections
  if (listen(server_socket, 5) < 0) error("Listen failed!");

  // Step 5: Accepting client connections
  int client_socket;
  struct sockaddr_in client_address;
  socklen_t client_address_len = sizeof(client_address);
  while (1) {
    client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_len);
    if (client_socket < 0) error("Client socket accept failed!");

    // Step 6: Receiving data from the client
    char buffer[BUF_SIZE];
    ssize_t received_bytes = recv(client_socket, buffer, BUF_SIZE, 0);
    if (received_bytes < 0) error("Receiving failed!");

    // Step 7: Sending data back to the client
    ssize_t sent_bytes = send(client_socket, buffer, received_bytes, 0);
    if (sent_bytes < 0) error("Sending failed!");

    // Step 8: Closing the client socket
    close(client_socket);
  }

  // Step 9: Closing the server socket
  close(server_socket);

  return 0;
}