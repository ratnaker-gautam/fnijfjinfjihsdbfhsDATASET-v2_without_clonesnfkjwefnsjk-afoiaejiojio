//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_BUFFER 1024

int main(void) {
  int sock, client_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[MAX_BUFFER];
  char message[100];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connection failed");
    exit(EXIT_FAILURE);
  }

  // Read a message from the client
  printf("Server waiting for client message...\n");
  scanf("%99s", message);
  printf("Server received message: %s\n", message);

  // Send a response back to the client
  sprintf(buffer, "Hello, client! This is the server's response.");
  send(sock, buffer, strlen(buffer), 0);

  // Accept a new client connection
  printf("Server accepting new client connection...\n");
  client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
  if (client_sock < 0) {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }

  // Read a message from the new client
  printf("Server waiting for new client message...\n");
  scanf("%99s", message);
  printf("Server received message from new client: %s\n", message);

  // Send a response back to the new client
  sprintf(buffer, "Hello, new client! This is the server's response.");
  send(client_sock, buffer, strlen(buffer), 0);

  // Close the sockets
  close(sock);
  close(client_sock);

  return 0;
}