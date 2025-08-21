//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: authentic
// Simple Web Server in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, client;
  struct sockaddr_in server, client_addr;
  char buffer[256];

  // create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // specify address and port
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // bind socket
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d\n", PORT);

  // accept incoming connections
  client = accept(sock, (struct sockaddr *)&client_addr, &client_addr);
  if (client < 0) {
    perror("accept failed");
    exit(1);
  }

  // receive message from client
  recv(client, buffer, 255, 0);

  // send message to client
  send(client, "Hello, World!", strlen("Hello, World!"), 0);

  // close socket
  close(sock);

  return 0;
}