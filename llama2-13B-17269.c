//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = inet_addr("127.0.0.1")
  };

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    exit(EXIT_FAILURE);
  }

  char buffer[BUFFER_SIZE];
  int recv_len = recv(sock, buffer, BUFFER_SIZE, 0);
  if (recv_len < 0) {
    perror("recv failed");
    exit(EXIT_FAILURE);
  }

  printf("Received message: %s\n", buffer);

  // Send a dynamic message using the `send` function
  char *message = "Hello, server!";
  int send_len = send(sock, message, strlen(message), 0);
  if (send_len < 0) {
    perror("send failed");
    exit(EXIT_FAILURE);
  }

  printf("Sent message: %s\n", message);

  // Close the socket
  close(sock);

  return 0;
}