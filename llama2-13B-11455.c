//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define MAX_MESSAGE_LENGTH 1024

int main(void)
{
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set address and port number
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, MAX_CLIENT_CONNECTIONS) < 0) {
    perror("Listening failed");
    exit(1);
  }

  // Accept an incoming connection
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("Accept failed");
    exit(1);
  }

  // Read data from the client
  char buffer[MAX_MESSAGE_LENGTH];
  read(client_sock, buffer, MAX_MESSAGE_LENGTH);
  printf("Received message: %s\n", buffer);

  // Send a grateful message back to the client
  char* message = "Thank you for connecting!";
  send(client_sock, message, strlen(message), 0);

  // Close the client socket
  close(client_sock);

  // Close the server socket
  close(sock);

  return 0;
}