//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the server's IP address and port number
#define SERVER_ADDRESS "192.168.1.100"
#define SERVER_PORT 8080

// Define the message that the client will send to the server
#define MESSAGE "Mayday! Mayday! This is a distress call from the last remaining survivors of the apocalypse."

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
  if (inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(1);
  }

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Send the message to the server
  if (send(sock, MESSAGE, strlen(MESSAGE), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive a response from the server
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  if (recv(sock, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the response from the server
  printf("Received response from server: %s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}