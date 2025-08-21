//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void serve_request(int sock) {
  socklen_t client_len = sizeof(struct sockaddr_in);
  struct sockaddr_in client;
  char buffer[1024];

  // Accept connection
  if (accept(sock, (struct sockaddr *)&client, &client_len) == 0) {
    printf("Connected by: %s\n", inet_ntoa(client.sin_addr));

    // Read request
    read(sock, buffer, 1024);
    printf("Request: %s\n", buffer);

    // Send response
    char* response = "Greetings, brave knight!";
    send(sock, response, strlen(response), 0);

    // Close connection
    close(sock);
  }
}

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    return 1;
  }

  // Bind socket to address and port
  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    return 1;
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    return 1;
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept and serve incoming connections
  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    serve_request(client_sock);
  }

  return 0;
}