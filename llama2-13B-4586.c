//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 2048

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr, client_addr;
  char buffer[MAX_CLIENT_LENGTH];
  int client_len = sizeof(client_addr);
  int server_len = sizeof(server_addr);
  int status;

  // Initialize server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Bind socket to address and port
  status = bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr));
  if (status < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  status = listen(sock, 3);
  if (status < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept incoming connection
    int client_sock = accept(sock, (struct sockaddr*) &client_addr, &client_len);
    if (client_sock < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Read message from client
    read(client_sock, buffer, MAX_CLIENT_LENGTH);
    printf("Received message from client: %s\n", buffer);

    // Send response to client
    char* message = "Thank you for connecting!";
    send(client_sock, message, strlen(message), 0);

    // Close connection
    close(client_sock);
  }

  return 0;
}