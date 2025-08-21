//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main(int argc, char **argv) {
  if (argc != 4) {
    printf("Usage: %s <server-address> <user> <password>\n", argv[0]);
    return 1;
  }

  // Create TCP socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    return 1;
  }

  // Get server address information
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);
  server_addr.sin_port = htons(110);

  // Connect to POP3 server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    close(sock);
    return 1;
  }

  // Receive welcome banner
  char buffer[1024];
  if (recv(sock, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    close(sock);
    return 1;
  }
  printf("%s", buffer);

  // Send user command
  sprintf(buffer, "USER %s\r\n", argv[2]);
  if (send(sock, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sock);
    return 1;
  }

  // Receive user response
  if (recv(sock, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    close(sock);
    return 1;
  }
  printf("%s", buffer);

  // Send password command
  sprintf(buffer, "PASS %s\r\n", argv[3]);
  if (send(sock, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sock);
    return 1;
  }

  // Receive password response
  if (recv(sock, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    close(sock);
    return 1;
  }
  printf("%s", buffer);

  // Send STAT command
  if (send(sock, "STAT\r\n", strlen("STAT\r\n"), 0) == -1) {
    perror("send");
    close(sock);
    return 1;
  }

  // Receive STAT response
  if (recv(sock, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    close(sock);
    return 1;
  }
  printf("%s", buffer);

  // Send LIST command
  if (send(sock, "LIST\r\n", strlen("LIST\r\n"), 0) == -1) {
    perror("send");
    close(sock);
    return 1;
  }

  // Receive LIST response
  while (recv(sock, buffer, sizeof(buffer), 0) != 0) {
    printf("%s", buffer);
  }

  // Send QUIT command
  if (send(sock, "QUIT\r\n", strlen("QUIT\r\n"), 0) == -1) {
    perror("send");
    close(sock);
    return 1;
  }

  // Receive QUIT response
  if (recv(sock, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    close(sock);
    return 1;
  }
  printf("%s", buffer);

  // Close socket
  close(sock);

  return 0;
}