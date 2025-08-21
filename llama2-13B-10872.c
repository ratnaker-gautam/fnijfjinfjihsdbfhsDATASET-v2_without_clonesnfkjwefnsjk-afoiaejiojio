//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, len;
  struct sockaddr_in server_addr;
  char message[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with your server IP
  server_addr.sin_port = htons(PORT);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Connect failed");
    exit(EXIT_FAILURE);
  }

  printf("Connected to the server\n");

  // Send a message to the server
  printf("Enter a message: ");
  fgets(message, sizeof(message), stdin);
  send(sock, message, strlen(message), 0);

  // Receive the echoed message from the server
  len = recv(sock, message, sizeof(message), 0);
  if (len < 0) {
    perror("Recv failed");
    exit(EXIT_FAILURE);
  }

  printf("Server echo: %s\n", message);

  // Close the socket
  close(sock);

  return 0;
}