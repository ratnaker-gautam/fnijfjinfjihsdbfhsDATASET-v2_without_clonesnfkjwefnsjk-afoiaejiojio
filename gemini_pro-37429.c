//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080
#define BUFF_SIZE 1024

int main() {
  // Create a socket for the client
  int client_sock = socket(AF_INET, SOCK_STREAM, 0);
  if (client_sock < 0) {
    perror("Error creating socket");
    return EXIT_FAILURE;
  }

  // Initialize the server address
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Connect to the server
  if (connect(client_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error connecting to server");
    return EXIT_FAILURE;
  }

  // Send a message to the server
  char message[] = "Hello from the client!";
  if (send(client_sock, message, strlen(message), 0) < 0) {
    perror("Error sending message");
    return EXIT_FAILURE;
  }

  // Receive a response from the server
  char response[BUFF_SIZE];
  if (recv(client_sock, response, BUFF_SIZE, 0) < 0) {
    perror("Error receiving response");
    return EXIT_FAILURE;
  }

  // Print the response from the server
  printf("Received response from server: %s\n", response);

  // Close the client socket
  close(client_sock);

  return EXIT_SUCCESS;
}