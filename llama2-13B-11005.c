//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define HOST "smtp.gmail.com"

int main(void) {
  int sock, port;
  struct sockaddr_in server;
  char buffer[1024];
  char recipient[100];
  char message[100];
  int status;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  inet_pton(AF_INET, HOST, &server.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connect failed");
    exit(EXIT_FAILURE);
  }

  // Prompt the user for the recipient and message
  printf("Enter recipient: ");
  fgets(recipient, 100, stdin);
  printf("Enter message: ");
  fgets(message, 100, stdin);

  // Send the email
  status = send(sock, message, strlen(message), 0);
  if (status < 0) {
    perror("send failed");
    exit(EXIT_FAILURE);
  }

  // Receive the response
  status = recv(sock, buffer, 1024, 0);
  if (status < 0) {
    perror("recv failed");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("%s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}