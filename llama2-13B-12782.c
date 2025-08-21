//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr;
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  int ret;

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Bind the socket to the address and port
  ret = bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (ret < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  ret = listen(sock, 3);
  if (ret < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection
  sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
  if (sock < 0) {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection accepted from client IP address %s and port %d...\n",
         inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

  // Send a happy message to the client
  char message[] = "Hello, happy client!";
  send(sock, message, strlen(message), 0);

  // Receive a happy message from the client
  char buffer[1024];
  recv(sock, buffer, 1024, 0);
  printf("Client said: %s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}