//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int listen_fd, client_fd;
  struct sockaddr_in listen_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[256];

  // Create a listening socket
  listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd == -1) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set up the listening address
  listen_addr.sin_family = AF_INET;
  listen_addr.sin_port = htons(PORT);
  listen_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the listening socket to the address and port
  if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(listen_fd, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    if ((client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Read data from the client
    read(client_fd, buffer, 256);

    // Check if the client is connecting from the loopback address
    if (inet_ntoa(client_addr.sin_addr) != "127.0.0.1") {
      printf("Blocking incoming connection from %s\n", inet_ntoa(client_addr.sin_addr));
      close(client_fd);
    } else {
      printf("Allowing incoming connection from %s\n", inet_ntoa(client_addr.sin_addr));
    }
  }

  return 0;
}