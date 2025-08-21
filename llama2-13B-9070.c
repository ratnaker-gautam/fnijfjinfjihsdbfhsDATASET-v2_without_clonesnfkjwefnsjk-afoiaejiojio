//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[256];

  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(12345);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
    perror("binding failed");
    exit(1);
  }

  listen(sock, 3);

  printf("Listening on port %d...\n", server_addr.sin_port);

  while (1) {
    port = accept(sock, NULL, NULL);
    if (port < 0) {
      perror("accept failed");
      exit(1);
    }

    printf("Connection from %s on port %d...\n",
           inet_ntoa(server_addr.sin_addr), port);

    // Scan the connected port
    printf("Scanning port %d...\n", port);
    scan_port(port);

    close(port);
  }

  return 0;
}

void scan_port(int port) {
  char buffer[256];
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in client_addr;

  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  client_addr.sin_family = AF_INET;
  client_addr.sin_port = htons(port);
  client_addr.sin_addr.s_addr = INADDR_ANY;

  if (connect(sock, (struct sockaddr*) &client_addr, sizeof(client_addr)) < 0) {
    perror("connect failed");
    exit(1);
  }

  printf("Connected to port %d on %s\n", port, inet_ntoa(client_addr.sin_addr));

  // Send a probe packet to the connected port
  send(sock, "HELLO", 5, 0);

  // Receive the response packet
  recv(sock, buffer, 256, 0);

  printf("Received response from %s on port %d: %s\n",
         inet_ntoa(client_addr.sin_addr), port, buffer);

  close(sock);
}