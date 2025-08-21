//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_BUF_SIZE 1024

int main() {
  // Declare the client's and server's sockets
  int client_socket, server_socket;
  struct sockaddr_in server_addr, client_addr;

  // Create the client's socket
  client_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (client_socket < 0) {
    perror("Error creating client socket");
    return -1;
  }

  // Set up the server's address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(143);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error connecting to server");
    return -1;
  }

  // Receive the welcome message from the server
  char buf[MAX_BUF_SIZE];
  recv(client_socket, buf, MAX_BUF_SIZE, 0);
  printf("%s", buf);

  // Send the LOGIN command to the server
  sprintf(buf, "LOGIN user password\r\n");
  send(client_socket, buf, strlen(buf), 0);

  // Receive the response from the server
  recv(client_socket, buf, MAX_BUF_SIZE, 0);
  printf("%s", buf);

  // Send the LIST command to the server
  sprintf(buf, "LIST \"\"\r\n");
  send(client_socket, buf, strlen(buf), 0);

  // Receive the response from the server
  recv(client_socket, buf, MAX_BUF_SIZE, 0);
  printf("%s", buf);

  // Send the QUIT command to the server
  sprintf(buf, "QUIT\r\n");
  send(client_socket, buf, strlen(buf), 0);

  // Close the client's socket
  close(client_socket);

  return 0;
}