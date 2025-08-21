//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: artistic
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_CLIENT_CONNECTIONS 10
#define BUFFER_SIZE 1024

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Create a server socket
  if (bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
    perror("Bind failed");
    return 1;
  }

  // Listen for incoming connections
  if (listen(sock, MAX_CLIENT_CONNECTIONS) < 0) {
    perror("Listen failed");
    return 1;
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept an incoming connection
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("Accept failed");
      continue;
    }

    // Read data from the client
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_sock, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
      perror("Read failed");
      close(client_sock);
      continue;
    }

    // Print the received message
    printf("Received message: %s\n", buffer);

    // Send a response back to the client
    char* message = "Hello, client!";
    int bytes_sent = send(client_sock, message, strlen(message), 0);
    if (bytes_sent < 0) {
      perror("Send failed");
      close(client_sock);
      continue;
    }

    printf("Message sent successfully\n");

    // Close the client socket
    close(client_sock);
  }

  return 0;
}