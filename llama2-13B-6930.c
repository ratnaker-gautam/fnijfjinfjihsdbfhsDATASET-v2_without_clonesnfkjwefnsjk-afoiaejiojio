//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("listen() failed");
    exit(EXIT_FAILURE);
  }

  char buffer[BUFFER_SIZE];
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept() failed");
    exit(EXIT_FAILURE);
  }

  printf("Client connected...\n");

  // Serve the HTML page
  char *html = "<!DOCTYPE html><html><body>Hello, world!</body></html>";
  send(client_sock, html, strlen(html), 0);

  // Close the socket
  close(client_sock);

  // Close the server socket
  close(sock);

  return 0;
}