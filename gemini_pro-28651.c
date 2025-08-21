//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main() {
  char *host = "example.com";
  int port = 21;
  char *username = "username";
  char *password = "password";
  char *remote_file = "remote_file";
  char *local_file = "local_file";

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    return 1;
  }

  // Connect to the FTP server
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = inet_addr(host);

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return 1;
  }

  // Receive the welcome message
  char buffer[BUFFER_SIZE];
  recv(sock, buffer, BUFFER_SIZE, 0);
  printf("Welcome message: %s\n", buffer);

  // Send the username
  sprintf(buffer, "USER %s\r\n", username);
  send(sock, buffer, strlen(buffer), 0);
  recv(sock, buffer, BUFFER_SIZE, 0);
  printf("Username message: %s\n", buffer);

  // Send the password
  sprintf(buffer, "PASS %s\r\n", password);
  send(sock, buffer, strlen(buffer), 0);
  recv(sock, buffer, BUFFER_SIZE, 0);
  printf("Password message: %s\n", buffer);

  // Send the RETR command
  sprintf(buffer, "RETR %s\r\n", remote_file);
  send(sock, buffer, strlen(buffer), 0);
  recv(sock, buffer, BUFFER_SIZE, 0);
  printf("RETR message: %s\n", buffer);

  // Receive the file data
  FILE *local_file_ptr = fopen(local_file, "w");
  if (local_file_ptr == NULL) {
    perror("fopen");
    return 1;
  }

  while (recv(sock, buffer, BUFFER_SIZE, 0) > 0) {
    fwrite(buffer, 1, BUFFER_SIZE, local_file_ptr);
  }

  fclose(local_file_ptr);

  // Send the QUIT command
  send(sock, "QUIT\r\n", strlen("QUIT\r\n"), 0);
  recv(sock, buffer, BUFFER_SIZE, 0);
  printf("QUIT message: %s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}