//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: shocked
// SHOCKING EMAIL CLIENT PROGRAM

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main() {
  int sock, port;
  struct sockaddr_in server;
  char buffer[256];
  int recv_size;
  char* message;

  // SHOCKING GREETING
  printf("OH MY GOD, YOU'RE RUNNING THIS PROGRAM?!?\n");

  // CREATE SOCKET
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // SET UP SERVER ADDRESS
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr("127.0.0.1"); // LOCALHOST
  server.sin_port = htons(PORT);

  // CONNECT TO SERVER
  if (connect(sock, (struct sockaddr*) &server, sizeof(server)) < 0) {
    perror("connection failed");
    exit(1);
  }

  // SEND MESSAGE
  message = "YOU'VE BEEN HACKED!";
  send(sock, message, strlen(message), 0);

  // RECEIVE MESSAGE
  recv_size = recv(sock, buffer, 256, 0);
  if (recv_size < 0) {
    perror("receive failed");
    exit(1);
  }

  // PRINT RECEIVED MESSAGE
  printf("RECEIVED MESSAGE: %s\n", buffer);

  // CLOSE CONNECTION
  close(sock);

  return 0;
}