//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(void) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];
  int bytes_sent, bytes_recv;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the socket
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection
  client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
  if (client_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection accepted from client %s...\n", inet_ntoa(client.sin_addr));

  // Send and receive data
  while ((bytes_sent = send(client_sock, "Hello, client!", 13, 0)) > 0) {
    printf("Server sent %d bytes to client...\n", bytes_sent);
    bytes_recv = recv(client_sock, buffer, BUFFER_SIZE, 0);
    if (bytes_recv > 0) {
      printf("Client sent %d bytes to server...\n", bytes_recv);
      printf("Received message: %s\n", buffer);
    } else {
      printf("Client disconnected...\n");
      break;
    }
  }

  if (bytes_sent < 0) {
    perror("Send failed");
  }

  // Close the socket
  close(client_sock);

  // Close the server socket
  close(sock);

  return 0;
}