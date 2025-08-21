//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

int main() {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    exit(1);
  }

  // Connect to the server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Send a message to the server
  char *message = "Hello from client";
  if (send(sock, message, strlen(message), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive a message from the server
  char buffer[BUFFER_SIZE];
  if (recv(sock, buffer, BUFFER_SIZE, 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the message from the server
  printf("Received from server: %s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}