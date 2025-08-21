//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: excited
/*
* Excited Simple Web Server in C
*
* This program creates a simple web server that listens on port 8080
* and responds to HTTP requests with a static HTML page.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(void) {
  // Create a socket
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to the port
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  // Listen on the socket
  if (listen(server_fd, 3) < 0) {
    perror("listen");
    exit(1);
  }

  // Accept incoming connections
  while (1) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
      perror("accept");
      exit(1);
    }

    // Receive and process the HTTP request
    char buf[BUF_SIZE];
    int bytes_received = recv(client_fd, buf, BUF_SIZE, 0);
    if (bytes_received < 0) {
      perror("recv");
      exit(1);
    }

    // Send the HTTP response
    const char* response = "HTTP/1.0 200 OK\r\n"
                           "Content-Type: text/html\r\n"
                           "\r\n"
                           "<html><body>Hello, World!</body></html>";
    if (send(client_fd, response, strlen(response), 0) < 0) {
      perror("send");
      exit(1);
    }

    // Close the client socket
    close(client_fd);
  }

  // Close the server socket
  close(server_fd);

  return 0;
}