//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFERSIZE 1024

int main(int argc, char **argv) {
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <server IP address> <username> <password>\n", argv[0]);
    exit(1);
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    exit(1);
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(21);
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);

  if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  char buffer[BUFFERSIZE];

  // Receive welcome message
  recv(sock, buffer, BUFFERSIZE, 0);
  printf("%s", buffer);

  // Send username
  sprintf(buffer, "USER %s\r\n", argv[2]);
  send(sock, buffer, strlen(buffer), 0);

  // Receive username response
  recv(sock, buffer, BUFFERSIZE, 0);
  printf("%s", buffer);

  // Send password
  sprintf(buffer, "PASS %s\r\n", argv[3]);
  send(sock, buffer, strlen(buffer), 0);

  // Receive password response
  recv(sock, buffer, BUFFERSIZE, 0);
  printf("%s", buffer);

  // Send passive mode command
  sprintf(buffer, "PASV\r\n");
  send(sock, buffer, strlen(buffer), 0);

  // Receive passive mode response
  recv(sock, buffer, BUFFERSIZE, 0);
  printf("%s", buffer);

  // Parse passive mode response
  int port = 0;
  sscanf(buffer, "227 Entering Passive Mode (%d,%d,%d,%d,%d,%d)", &port);

  // Connect to data port
  int data_sock = socket(AF_INET, SOCK_STREAM, 0);
  if (data_sock == -1) {
    perror("socket");
    exit(1);
  }

  struct sockaddr_in data_addr;
  data_addr.sin_family = AF_INET;
  data_addr.sin_port = htons(port);
  data_addr.sin_addr.s_addr = inet_addr(argv[1]);

  if (connect(data_sock, (struct sockaddr *) &data_addr, sizeof(data_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Send LIST command
  sprintf(buffer, "LIST\r\n");
  send(data_sock, buffer, strlen(buffer), 0);

  // Receive LIST response
  while (recv(data_sock, buffer, BUFFERSIZE, 0) > 0) {
    printf("%s", buffer);
  }

  // Close data connection
  close(data_sock);

  // Send QUIT command
  sprintf(buffer, "QUIT\r\n");
  send(sock, buffer, strlen(buffer), 0);

  // Receive QUIT response
  recv(sock, buffer, BUFFERSIZE, 0);
  printf("%s", buffer);

  // Close control connection
  close(sock);

  return 0;
}