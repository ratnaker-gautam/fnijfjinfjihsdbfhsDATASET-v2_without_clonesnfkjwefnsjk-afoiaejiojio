//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_MESSAGE_LEN 256

int main(int argc, char *argv[]) {
  int sock = 0; // socket handle
  struct sockaddr_in server_addr, client_addr; // address structures
  socklen_t client_len = 0; // length of client address
  char buffer[MAX_MESSAGE_LEN]; // message buffer

  // create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(1);
  }

  // set address and port for server
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8888);

  // bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(1);
  }

  // listen for incoming connections
  if (listen(sock, 5) < 0) {
    perror("listen() failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // accept an incoming connection
    client_len = sizeof(client_addr);
    if ((sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
      perror("accept() failed");
      exit(1);
    }

    // receive message from client
    recv(sock, buffer, MAX_MESSAGE_LEN, 0);
    printf("Client message: %s\n", buffer);

    // send response back to client
    send(sock, "Hello, client!", 13, 0);

    // close the socket
    close(sock);
  }

  return 0;
}