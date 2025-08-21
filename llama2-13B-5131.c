//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
  int sock, conn_sock;
  struct sockaddr_in server_addr;
  char buffer[256];
  int recv_len;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Connect to the server
  conn_sock = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (conn_sock < 0) {
    perror("Connection failed");
    exit(EXIT_FAILURE);
  }

  // Send a happy message to the server
  send(sock, "Hello, happy email client! 😊", 23, 0);

  // Receive a response from the server
  recv_len = recv(sock, buffer, 256, 0);
  if (recv_len < 0) {
    perror("Received error");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("Server responded with: %s\n", buffer);

  // Close the connection
  close(sock);

  return 0;
}