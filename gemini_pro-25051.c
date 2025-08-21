//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Variables for server and client sockets
  int server_socket, client_socket;

  // Variables for communication
  struct sockaddr_in server_address, client_address;
  int client_address_length;

  // Variables for message passing
  char message[1024];

  // Create the server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Could not create server socket");
    return -1;
  }

  // Set up the server address
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Bind the server socket to the address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("Could not bind server socket");
    return -1;
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) == -1) {
    perror("Could not listen for incoming connections");
    return -1;
  }

  // Accept an incoming connection
  client_address_length = sizeof(client_address);
  client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
  if (client_socket == -1) {
    perror("Could not accept incoming connection");
    return -1;
  }

  // Send a welcome message to the client
  strcpy(message, "Welcome to the TCP/IP server!");
  if (send(client_socket, message, strlen(message), 0) == -1) {
    perror("Could not send welcome message");
    return -1;
  }

  // Receive a message from the client
  if (recv(client_socket, message, sizeof(message), 0) == -1) {
    perror("Could not receive message from client");
    return -1;
  }

  // Print the message from the client
  printf("Client message: %s\n", message);

  // Send a reply to the client
  strcpy(message, "Thank you for the message!");
  if (send(client_socket, message, strlen(message), 0) == -1) {
    perror("Could not send reply to client");
    return -1;
  }

  // Close the client socket
  close(client_socket);

  // Close the server socket
  close(server_socket);

  return 0;
}