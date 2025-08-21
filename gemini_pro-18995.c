//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080
#define MAX_LENGTH 1024

int main() {
  int client_socket;
  struct sockaddr_in server_address;
  char buffer[MAX_LENGTH];
  int bytes_received;

  // Create a client socket
  client_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (client_socket < 0) {
    perror("socket");
    return -1;
  }

  // Set the server address
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(PORT);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Connect to the server
  if (connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("connect");
    return -1;
  }

  // Send a message to the server
  printf("Enter a message to send to the server: ");
  fgets(buffer, MAX_LENGTH, stdin);
  send(client_socket, buffer, strlen(buffer), 0);

  // Receive a message from the server
  bytes_received = recv(client_socket, buffer, MAX_LENGTH, 0);
  if (bytes_received < 0) {
    perror("recv");
    return -1;
  }

  // Print the message from the server
  printf("Message from the server: %s", buffer);

  // Close the client socket
  close(client_socket);

  return 0;
}