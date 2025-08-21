//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 8080
#define ALLOWED_IP "192.168.1.100"

int main(int argc, char *argv[]) {
  int sock, cli_sock;
  struct sockaddr_in cli_addr, own_addr;
  socklen_t cli_len = sizeof(cli_addr);
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the socket address structure
  memset(&own_addr, 0, sizeof(own_addr));
  own_addr.sin_family = AF_INET;
  own_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  own_addr.sin_port = htons(PORT);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&own_addr, sizeof(own_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    cli_sock = accept(sock, (struct sockaddr *)&cli_addr, &cli_len);
    if (cli_sock < 0) {
      perror("Accept failed");
      continue;
    }

    // Check if the incoming connection is from the allowed IP address
    if (inet_pton(AF_INET, ALLOWED_IP, &cli_addr.sin_addr) <= 0) {
      // If not, drop the connection
      close(cli_sock);
      continue;
    }

    // Read data from the client
    read(cli_sock, buffer, 256);

    // Print the received data
    printf("Received data: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    send(cli_sock, message, strlen(message), 0);

    // Close the connection
    close(cli_sock);
  }

  return 0;
}