//LLAMA2-13B DATASET v1.0 Category: Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock1, sock2, server_fd;
  struct sockaddr_in server, client1, client2;
  socklen_t client_len = sizeof(struct sockaddr_in);
  char buffer1[1024], buffer2[1024];
  int num1, num2, sum = 0;

  // Create sockets
  sock1 = socket(AF_INET, SOCK_STREAM, 0);
  sock2 = socket(AF_INET, SOCK_STREAM, 0);

  // Set up server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind server socket to address and port
  bind(sock1, (struct sockaddr *)&server, sizeof(server));

  // Listen for incoming connections
  listen(sock1, 3);

  // Accept incoming connections
  server_fd = accept(sock1, (struct sockaddr *)&client1, &client_len);
  printf("Client connected\n");

  // Receive first number from client
  read(server_fd, buffer1, 1024);
  num1 = atoi(buffer1);
  printf("Received first number: %d\n", num1);

  // Accept second incoming connection
  server_fd = accept(sock1, (struct sockaddr *)&client2, &client_len);
  printf("Second client connected\n");

  // Receive second number from client
  read(server_fd, buffer2, 1024);
  num2 = atoi(buffer2);
  printf("Received second number: %d\n", num2);

  // Calculate and print the average
  sum = num1 + num2;
  printf("Average: %d\n", sum / 2);

  // Close sockets
  close(sock1);
  close(sock2);

  return 0;
}