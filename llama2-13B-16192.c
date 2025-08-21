//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT_START 1024
#define PORT_END 65535

int main() {
  int listen_fd, client_fd;
  struct sockaddr_in listen_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[256];

  // Set up the listening socket
  listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }
  printf("Listening on port %d...\n", PORT_START);

  // Set up the address structure
  listen_addr.sin_family = AF_INET;
  listen_addr.sin_port = htons(PORT_START);
  listen_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the address structure
  if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(listen_fd, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening for incoming connections...\n");

  while (1) {
    // Accept an incoming connection
    client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
      perror("accept failed");
      continue;
    }

    // Greet the client! 👋
    printf("Welcome, %s! You've connected to my firewall! 😊\n", inet_ntoa(client_addr.sin_addr));

    // Read data from the client
    read(client_fd, buffer, 256);
    printf("Client said: %s\n", buffer);

    // Check if the client is trying to connect to a forbidden port
    if (buffer[0] == 'c' && buffer[1] == 'o' && buffer[2] == 'n' && buffer[3] == 'e' && buffer[4] == 'c' && buffer[5] == 't') {
      // If so, drop the connection! 😈
      printf("Forbidden port attempt detected! 🚫\n");
      close(client_fd);
      continue;
    }

    // If the client is not trying to connect to a forbidden port, allow the connection! 😊
    printf("Connection allowed! 👍\n");

    // Send a happy message back to the client! 😊
    send(client_fd, "Hello, client! 😊", 13, 0);

    // Close the connection
    close(client_fd);
  }

  return 0;
}