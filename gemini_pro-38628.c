//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_MESSAGE_SIZE 1024

int main() {
  int server_fd, client_fd, status;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;
  char message[MAX_MESSAGE_SIZE];

  // Create the server socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(PORT);

  // Bind the server socket to the address
  status = bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr));
  if (status == -1) {
    perror("bind");
    close(server_fd);
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  status = listen(server_fd, BACKLOG);
  if (status == -1) {
    perror("listen");
    close(server_fd);
    return EXIT_FAILURE;
  }

  // Accept incoming connections
  client_addr_len = sizeof(client_addr);
  while (1) {
    client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_addr_len);
    if (client_fd == -1) {
      perror("accept");
      continue;
    }

    // Receive messages from the client
    while (1) {
      memset(message, 0, sizeof(message));
      status = recv(client_fd, message, MAX_MESSAGE_SIZE, 0);
      if (status == -1) {
        perror("recv");
        break;
      }
      if (status == 0) {
        printf("Client disconnected\n");
        break;
      }

      // Process the message
      printf("Received message: %s\n", message);
      
      // Send a message back to the client
      strcpy(message, "Hello from the server!");
      status = send(client_fd, message, strlen(message) + 1, 0);
      if (status == -1) {
        perror("send");
        break;
      }
    }

    // Close the client socket
    close(client_fd);
  }

  // Close the server socket
  close(server_fd);

  return EXIT_SUCCESS;
}