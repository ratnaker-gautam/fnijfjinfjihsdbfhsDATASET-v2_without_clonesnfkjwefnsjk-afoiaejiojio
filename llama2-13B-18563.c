//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr("127.0.0.1");
  server.sin_port = htons(PORT);

  // Bind the socket
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening for incoming connections...\n");

  // Accept an incoming connection
  client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  printf("Connection accepted from client IP address: %s\n", inet_ntoa(client.sin_addr));

  // Send and receive data
  while (1) {
    printf("Please enter some data to send: ");
    fgets(buffer, BUFFER_SIZE, stdin);
    send(client_sock, buffer, strlen(buffer), 0);

    char *recv_buffer = malloc(BUFFER_SIZE);
    recv(client_sock, recv_buffer, BUFFER_SIZE, 0);
    printf("Received message: %s\n", recv_buffer);

    free(recv_buffer);
  }

  // Close the socket
  close(client_sock);

  return 0;
}