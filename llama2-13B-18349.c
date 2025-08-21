//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: surprised
// Surprised Email Client

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
  int sock, client_len;
  struct sockaddr_in server, client;
  char buffer[256];
  int bytes_sent, bytes_received;

  // Connect to the server
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr("127.0.0.1");
  server.sin_port = htons(PORT);

  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Connect failed");
    exit(EXIT_FAILURE);
  }

  printf("Surprised Email Client: Connected to the server\n");

  // Read from the server
  while (1) {
    bytes_received = recv(sock, buffer, 256, 0);
    if (bytes_received < 0) {
      perror("Recv failed");
      exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);

    // Send a response
    strcpy(buffer, "Hello, server!");
    bytes_sent = send(sock, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
      perror("Send failed");
      exit(EXIT_FAILURE);
    }

    printf("Sent message: %s\n", buffer);
  }

  // Close the connection
  close(sock);

  return 0;
}