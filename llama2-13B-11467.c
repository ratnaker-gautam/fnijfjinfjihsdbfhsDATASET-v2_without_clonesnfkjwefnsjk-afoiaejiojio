//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Read data from the client
    read(client_sock, buffer, 256);

    // Check if the client's IP address is 127.0.0.1
    if (buffer[0] != '1' || buffer[1] != '2' || buffer[2] != '7' || buffer[3] != '.') {
      // Block the connection if the client's IP address is not 127.0.0.1
      close(client_sock);
      printf("Blocked connection from %s\n", inet_ntoa(client_addr.sin_addr));
      continue;
    }

    // Allow the connection if the client's IP address is 127.0.0.1
    close(client_sock);
    printf("Allowed connection from %s\n", inet_ntoa(client_addr.sin_addr));
  }

  return 0;
}