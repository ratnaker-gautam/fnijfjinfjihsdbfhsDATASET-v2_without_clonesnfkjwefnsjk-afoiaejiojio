//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
  int sock;
  struct sockaddr_in server;
  char buf[BUF_SIZE];
  int n;

  // Create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  // Set address and port
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr("127.0.0.1");
  server.sin_port = htons(PORT);

  // Connect to server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connect failed");
    exit(1);
  }

  // Send message to server
  n = write(sock, "Hello, World!", 13);
  if (n < 0) {
    perror("write failed");
    exit(1);
  }

  // Read message from server
  n = read(sock, buf, BUF_SIZE);
  if (n < 0) {
    perror("read failed");
    exit(1);
  }

  printf("Received message: %s\n", buf);

  // Close socket
  close(sock);

  return 0;
}