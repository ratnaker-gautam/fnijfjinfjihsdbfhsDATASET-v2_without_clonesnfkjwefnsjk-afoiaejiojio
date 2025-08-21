//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the client-side function
void client_function() {
  // Create a socket
  int client_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (client_socket < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Create an address structure
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(5000);
  server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("Error connecting to server");
    exit(EXIT_FAILURE);
  }

  // Send a message to the server
  char message[100];
  printf("Enter a message: ");
  fgets(message, sizeof(message), stdin);

  // Send the message to the server
  send(client_socket, message, strlen(message), 0);

  // Receive a response from the server
  char response[100];
  recv(client_socket, response, sizeof(response), 0);

  // Print the response
  printf("Server response: %s\n", response);

  // Close the connection
  close(client_socket);
}

// Define the server-side function
void server_function() {
  // Create a socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Create an address structure
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(5000);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Bind to the socket
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("Error binding to socket");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  int backlog = 5;
  if (listen(server_socket, backlog) < 0) {
    perror("Error listening for connections");
    exit(EXIT_FAILURE);
  }

  // Accept a client connection
  int client_socket = accept(server_socket, NULL, NULL);
  if (client_socket < 0) {
    perror("Error accepting client connection");
    exit(EXIT_FAILURE);
  }

  // Receive a message from the client
  char message[100];
  recv(client_socket, message, sizeof(message), 0);

  // Send a response to the client
  char response[100];
  sprintf(response, "Message received: %s", message);

  // Send the response to the client
  send(client_socket, response, strlen(response), 0);

  // Close the connection
  close(client_socket);
}

int main() {
  // Call the client function
  client_function();

  // Call the server function
  server_function();

  return 0;
}