//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr;
  char buffer[BUFFER_SIZE];

  // Curious server startup
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Bind failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("Listen failed");
    exit(1);
  }

  printf("Curious chat server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept curious connections
    socklen_t client_len = sizeof(struct sockaddr);
    int client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_len);

    printf("New client connection from IP %s, port %d...\n",
           inet_ntoa(server_addr.sin_addr), server_addr.sin_port);

    // Read curious messages
    read(client_sock, buffer, BUFFER_SIZE);
    printf("Client message: %s\n", buffer);

    // Send curious responses
    char *message = "Curious chat server says: Hello, client!";
    send(client_sock, message, strlen(message), 0);

    // Close curious connection
    close(client_sock);
  }

  return 0;
}