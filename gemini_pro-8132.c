//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define BUFF_SIZE 1024

int main() {
  // Create a socket.
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to an address.
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(PORT);
  if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections.
  if (listen(sock, 5) < 0) {
    perror("listen");
    return EXIT_FAILURE;
  }

  printf("Server is ready to accept connections on port %d.\n", PORT);

  // Accept an incoming connection.
  int client_sock;
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  while ((client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len)) >= 0) {
    printf("New connection from %s:%d.\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Read the request from the client.
    char request[BUFF_SIZE];
    int bytes_read = read(client_sock, request, BUFF_SIZE);
    if (bytes_read < 0) {
      perror("read");
      continue;
    }

    // Parse the request.
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");

    // Handle the request.
    char response[BUFF_SIZE];
    if (strcmp(method, "GET") == 0) {
      if (strcmp(path, "/") == 0) {
        // Send the homepage.
        strcpy(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>");
      } else {
        // Send a 404 error.
        strcpy(response, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<h1>404 Not Found</h1>");
      }
    } else {
      // Send a 501 error.
      strcpy(response, "HTTP/1.1 501 Not Implemented\r\nContent-Type: text/html\r\n\r\n<h1>501 Not Implemented</h1>");
    }

    // Send the response to the client.
    write(client_sock, response, strlen(response));

    // Close the client socket.
    close(client_sock);
  }

  // Close the server socket.
  close(sock);

  return EXIT_SUCCESS;
}