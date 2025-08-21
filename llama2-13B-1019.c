//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock; // socket
  struct sockaddr_in server, client; // socket addresses
  socklen_t client_len = sizeof(client); // size of client address
  char buffer[256]; // buffer for incoming data

  // create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // bind socket
  if (bind(sock, (struct sockaddr*) &server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening for incoming connections...\n");

  // accept incoming connection
  client_len = sizeof(client);
  sock = accept(sock, (struct sockaddr*) &client, &client_len);
  if (sock < 0) {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection accepted from client IP address: %s\n",
         inet_ntoa(client.sin_addr));

  // send and receive data
  while (1) {
    printf("Client: ");
    fgets(buffer, 256, stdin);
    send(sock, buffer, strlen(buffer), 0);

    char *recv_buffer = malloc(256);
    recv(sock, recv_buffer, 256, 0);
    printf("Server: %s\n", recv_buffer);

    free(recv_buffer);
  }

  // close socket
  close(sock);

  return 0;
}