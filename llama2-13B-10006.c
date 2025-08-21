//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void)
{
  int server_fd, client_fd;
  socklen_t client_len = sizeof(struct sockaddr_in);
  struct sockaddr_in server, client;
  char buffer[256];

  // Create the server socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket to the address and port
  if (bind(server_fd, (struct sockaddr*) &server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    client_fd = accept(server_fd, (struct sockaddr*) &client, &client_len);
    if (client_fd < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Read data from the client
    read(client_fd, buffer, 256);
    printf("Client message: %s\n", buffer);

    // Send a grateful response back to the client
    char* message = "Thank you for connecting!";
    send(client_fd, message, strlen(message), 0);

    // Close the client socket
    close(client_fd);
  }

  return 0;
}