//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock, cli_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[1024];
  int bytes_recv = 0;

  // Create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up server address
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind socket to address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept incoming connection
    if ((cli_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("accept failed");
      continue;
    }

    // Read request from client
    bytes_recv = read(cli_sock, buffer, 1024);
    if (bytes_recv < 0) {
      perror("read failed");
      close(cli_sock);
      continue;
    }

    // Print received request
    printf("Received request: %s\n", buffer);

    // Calculate and print response
    int response = 200;
    char *response_str = "OK";
    if (strcmp(buffer, "GET /") == 0) {
      response = 200;
      response_str = "OK";
    } else if (strcmp(buffer, "GET /index.html") == 0) {
      response = 200;
      response_str = "OK";
    } else {
      response = 404;
      response_str = "Not Found";
    }
    printf("Response: %d %s\n", response, response_str);

    // Send response to client
    if (write(cli_sock, response_str, strlen(response_str)) < 0) {
      perror("write failed");
    }

    close(cli_sock);
  }

  close(sock);
  return 0;
}