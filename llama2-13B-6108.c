//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main(void) {
  int sock;
  struct sockaddr_in server;
  char buffer[256];
  int recv_size;
  char sender[100];
  char subject[100];
  char body[500];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connection failed");
    exit(1);
  }

  // Send a HELO command
  send(sock, "HELO client\r\n", 9, 0);

  // Receive the greeting from the server
  recv_size = recv(sock, buffer, 256, 0);
  if (recv_size < 0) {
    perror("receive failed");
    exit(1);
  }

  // Print the greeting from the server
  printf("%s\n", buffer);

  // Get the sender's email address
  sender[0] = '\0';
  recv_size = recv(sock, sender, 100, 0);
  if (recv_size < 0) {
    perror("receive failed");
    exit(1);
  }

  // Get the subject of the email
  subject[0] = '\0';
  recv_size = recv(sock, subject, 100, 0);
  if (recv_size < 0) {
    perror("receive failed");
    exit(1);
  }

  // Get the body of the email
  body[0] = '\0';
  recv_size = recv(sock, body, 500, 0);
  if (recv_size < 0) {
    perror("receive failed");
    exit(1);
  }

  // Print the email
  printf("Sender: %s\nSubject: %s\nBody: %s\n", sender, subject, body);

  // Close the socket
  close(sock);

  return 0;
}