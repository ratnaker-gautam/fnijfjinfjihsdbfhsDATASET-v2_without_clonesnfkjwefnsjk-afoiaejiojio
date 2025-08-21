//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr;
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[256];

  // Server side
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening for connections...\n");

  while (1) {
    client_len = sizeof(client_addr);
    if (accept(sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
      perror("accept failed");
      continue;
    }

    printf("Connection accepted from client IP: %s\n",
           inet_ntoa(client_addr.sin_addr));

    // Send a greeting message
    send(sock, "Hello, client!", 13, 0);

    // Receive a message from the client
    recv(sock, buffer, 256, 0);
    printf("Received message from client: %s\n", buffer);

    // Send a response message
    send(sock, "Thank you, client!", 13, 0);

    // Close the connection
    close(sock);
  }

  return 0;
}