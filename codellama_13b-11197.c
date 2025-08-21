//Code Llama-13B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Sherlock Holmes
/*
 * A Simple HTTP Proxy written in C
 *
 * Author: [Your Name]
 * Date: [Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFSIZE 1024
#define LISTEN_PORT 8080
#define MAX_CLIENTS 5

int main() {
  int listen_fd, client_fd, n;
  char buf[BUFSIZE];
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);

  // Create a socket
  listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(LISTEN_PORT);

  // Bind the socket to the server address
  if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(listen_fd, MAX_CLIENTS) < 0) {
    perror("listen() failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", LISTEN_PORT);

  while (1) {
    // Accept an incoming connection
    client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
      perror("accept() failed");
      exit(EXIT_FAILURE);
    }

    printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Receive data from the client
    n = recv(client_fd, buf, BUFSIZE, 0);
    if (n < 0) {
      perror("recv() failed");
      exit(EXIT_FAILURE);
    }

    // Print the received data
    printf("Received from client: %s\n", buf);

    // Send a response to the client
    n = send(client_fd, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n", 40, 0);
    if (n < 0) {
      perror("send() failed");
      exit(EXIT_FAILURE);
    }

    printf("Sent response to client.\n");

    // Close the connection
    close(client_fd);
  }

  return 0;
}