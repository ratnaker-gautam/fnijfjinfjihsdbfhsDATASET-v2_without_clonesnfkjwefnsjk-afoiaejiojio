//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[1024];
  int bytes_sent, bytes_recv;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection
  client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  printf("Connection accepted from client IP address %s and port %d\n",
         inet_ntoa(client.sin_addr), ntohs(client.sin_port));

  // Read data from the client
  bytes_recv = recv(client_sock, buffer, 1024, 0);
  if (bytes_recv < 0) {
    perror("recv failed");
    exit(1);
  }
  printf("Received message from client: %s\n", buffer);

  // Send a response back to the client
  strcpy(buffer, "Hello, client!");
  bytes_sent = send(client_sock, buffer, strlen(buffer), 0);
  if (bytes_sent < 0) {
    perror("send failed");
    exit(1);
  }
  printf("Sent message to client: %s\n", buffer);

  // Close the client socket
  close(client_sock);

  // Close the server socket
  close(sock);

  return 0;
}