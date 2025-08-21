//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
  int sock, port;
  struct sockaddr_in server_addr;
  char *host_name;

  // Initialize the socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    exit(EXIT_FAILURE);
  }

  // Print the server's banner
  printf("Connected to %s\n", inet_ntoa(server_addr.sin_addr));

  // Loop through the port range
  for (port = 1; port <= PORT_RANGE; port++) {
    // Send a SYN packet to the server
    send(sock, &port, 1, 0);

    // Receive the response
    char buffer[1024];
    recv(sock, buffer, 1024, 0);

    // Print the received packet
    printf("%d: %s\n", port, buffer);
  }

  // Close the socket
  close(sock);

  return 0;
}