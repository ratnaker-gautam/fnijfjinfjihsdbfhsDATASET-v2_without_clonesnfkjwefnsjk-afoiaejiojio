//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: paranoid
// pop3_client.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define POP3_CMD_SIZE 1024
#define POP3_RESP_SIZE 1024

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("Usage: %s <server> <username>\n", argv[0]);
    return 1;
  }

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Initialize address struct
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);

  // Connect to server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return 1;
  }

  // Send username
  char cmd[POP3_CMD_SIZE];
  snprintf(cmd, POP3_CMD_SIZE, "USER %s\r\n", argv[2]);
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive response
  char resp[POP3_RESP_SIZE];
  if (recv(sock, resp, POP3_RESP_SIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s\n", resp);

  // Send PASS
  snprintf(cmd, POP3_CMD_SIZE, "PASS <password>\r\n");
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive response
  if (recv(sock, resp, POP3_RESP_SIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s\n", resp);

  // Send STAT
  snprintf(cmd, POP3_CMD_SIZE, "STAT\r\n");
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive response
  if (recv(sock, resp, POP3_RESP_SIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s\n", resp);

  // Send LIST
  snprintf(cmd, POP3_CMD_SIZE, "LIST\r\n");
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive response
  if (recv(sock, resp, POP3_RESP_SIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s\n", resp);

  // Send RETR
  snprintf(cmd, POP3_CMD_SIZE, "RETR 1\r\n");
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive response
  if (recv(sock, resp, POP3_RESP_SIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s\n", resp);

  // Send DELE
  snprintf(cmd, POP3_CMD_SIZE, "DELE 1\r\n");
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive response
  if (recv(sock, resp, POP3_RESP_SIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s\n", resp);

  // Send RSET
  snprintf(cmd, POP3_CMD_SIZE, "RSET\r\n");
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive response
  if (recv(sock, resp, POP3_RESP_SIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s\n", resp);

  // Send QUIT
  snprintf(cmd, POP3_CMD_SIZE, "QUIT\r\n");
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive response
  if (recv(sock, resp, POP3_RESP_SIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s\n", resp);

  // Close socket
  close(sock);

  return 0;
}