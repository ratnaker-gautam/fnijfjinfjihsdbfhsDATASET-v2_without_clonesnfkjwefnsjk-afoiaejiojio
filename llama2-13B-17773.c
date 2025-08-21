//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <arpa/nameser.h>

#define PORT 8025
#define MAX_LENGTH 1024

void main() {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[MAX_LENGTH];
  int status;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Connection failed");
    exit(EXIT_FAILURE);
  }

  // Print a happy message
  printf("🐰 Hi there! I'm a happy email client! 🐰\n");

  // Read from the client
  while (1) {
    printf("👋 Hello! What's your message? ");
    fgets(buffer, MAX_LENGTH, stdin);
    printf("👍 Got it! Sending... 💨\n");

    // Send the message to the server
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
      perror("Send failed");
      exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    // Read the response from the server
    printf("📣 Server replied: %s\n", buffer);
    read(client_sock, buffer, MAX_LENGTH);

    // Close the client socket
    close(client_sock);
  }

  // Close the server socket
  close(sock);

  return 0;
}