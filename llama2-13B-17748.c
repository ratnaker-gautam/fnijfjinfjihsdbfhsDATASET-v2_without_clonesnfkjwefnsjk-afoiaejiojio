//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 2048

int main(void) {
  int sock = 0; // Socket handle
  struct sockaddr_in server, client; // Server and client address structures
  socklen_t client_len = sizeof(client); // Client address length
  char buffer[2048]; // Buffer for sending and receiving data
  int bytes_sent = 0; // Bytes sent
  int bytes_received = 0; // Bytes received

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number for the server
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(8080);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming client connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server.sin_port);

  // Accept an incoming client connection
  sock = accept(sock, (struct sockaddr *)&client, &client_len);
  if (sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Client connected from address %s port %d...\n",
         inet_ntoa(client.sin_addr), ntohs(client.sin_port));

  // Read data from the client
  bytes_received = recv(sock, buffer, MAX_CLIENT_LENGTH, 0);
  if (bytes_received < 0) {
    perror("Recv failed");
    exit(EXIT_FAILURE);
  }

  // Print the received data
  printf("Received message from client: %s\n", buffer);

  // Send a response back to the client
  strcpy(buffer, "Hello, client!");
  bytes_sent = send(sock, buffer, strlen(buffer), 0);
  if (bytes_sent < 0) {
    perror("Send failed");
    exit(EXIT_FAILURE);
  }

  printf("Sent message to client: %s\n", buffer);

  // Close the client socket
  close(sock);

  return 0;
}