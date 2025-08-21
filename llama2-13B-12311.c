//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main() {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 1;
  }

  // Set address and port number
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    return 1;
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    return 1;
  }

  // Accept an incoming connection
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    return 1;
  }

  // Greet the client! 👋
  printf("Welcome, client! 😊\n");

  // Read data from the client
  char buffer[1024];
  int bytes_read = read(client_sock, buffer, 1024);
  if (bytes_read < 0) {
    perror("read failed");
    return 1;
  }

  // Print the received data
  printf("Received message: %s\n", buffer);

  // Send a response back to the client
  char* message = "Hello, client! 😊";
  int bytes_sent = send(client_sock, message, strlen(message), 0);
  if (bytes_sent < 0) {
    perror("send failed");
    return 1;
  }

  // Close the socket
  close(client_sock);

  // Print a success message
  printf("Connection successful! 👍\n");

  return 0;
}