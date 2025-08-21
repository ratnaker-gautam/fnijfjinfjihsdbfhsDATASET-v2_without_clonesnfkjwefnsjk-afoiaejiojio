//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include <time.h>

#define IMAP_PORT 143

int main() {
  // Create a socket for the IMAP connection
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    return 1;
  }

  // Connect to the IMAP server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  server_addr.sin_port = htons(IMAP_PORT);

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return 1;
  }

  // Send the IMAP LOGIN command
  char login_cmd[1024];
  snprintf(login_cmd, sizeof(login_cmd), "LOGIN username password\r\n");

  if (send(sock, login_cmd, strlen(login_cmd), 0) == -1) {
    perror("send");
    return 1;
  }

  // Receive the IMAP LOGIN response
  char login_resp[1024];
  if (recv(sock, login_resp, sizeof(login_resp), 0) == -1) {
    perror("recv");
    return 1;
  }

  // Check if the IMAP LOGIN response is successful
  if (strncmp(login_resp, "+OK LOGIN successful", 20) != 0) {
    fprintf(stderr, "IMAP LOGIN failed: %s\n", login_resp);
    return 1;
  }

  // Send the IMAP LIST command
  char list_cmd[1024];
  snprintf(list_cmd, sizeof(list_cmd), "LIST \"\" *\r\n");

  if (send(sock, list_cmd, strlen(list_cmd), 0) == -1) {
    perror("send");
    return 1;
  }

  // Receive the IMAP LIST response
  char list_resp[1024];
  if (recv(sock, list_resp, sizeof(list_resp), 0) == -1) {
    perror("recv");
    return 1;
  }

  // Parse the IMAP LIST response
  char *line;
  while ((line = strtok(list_resp, "\r\n")) != NULL) {
    if (strncmp(line, "* LIST", 6) == 0) {
      char *mailbox_name = strtok(NULL, " ");
      printf("Mailbox: %s\n", mailbox_name);
    }
  }

  // Send the IMAP LOGOUT command
  char logout_cmd[1024];
  snprintf(logout_cmd, sizeof(logout_cmd), "LOGOUT\r\n");

  if (send(sock, logout_cmd, strlen(logout_cmd), 0) == -1) {
    perror("send");
    return 1;
  }

  // Close the IMAP connection
  close(sock);

  return 0;
}