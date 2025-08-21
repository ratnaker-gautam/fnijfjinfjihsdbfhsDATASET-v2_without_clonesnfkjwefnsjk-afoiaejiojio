//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: authentic
#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 25

int main() {
  int sock;
  struct sockaddr_in serveraddr;
  char buffer[4096];
  int len;

  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  serveraddr.sin_family = AF_INET;
  serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
  serveraddr.sin_port = htons(PORT);

  if (connect(sock, (struct sockaddr *) &serveraddr, sizeof(serveraddr)) == -1) {
    perror("Error connecting to server");
    exit(EXIT_FAILURE);
  }

  // SMTP conversation
  strcpy(buffer, "HELO localhost\r\n");
  len = strlen(buffer);
  send(sock, buffer, len, 0);
  recv(sock, buffer, sizeof(buffer), 0);
  printf("HELO response: %s\n", buffer);

  strcpy(buffer, "MAIL FROM: sender@example.com\r\n");
  len = strlen(buffer);
  send(sock, buffer, len, 0);
  recv(sock, buffer, sizeof(buffer), 0);
  printf("MAIL FROM response: %s\n", buffer);

  strcpy(buffer, "RCPT TO: recipient@example.com\r\n");
  len = strlen(buffer);
  send(sock, buffer, len, 0);
  recv(sock, buffer, sizeof(buffer), 0);
  printf("RCPT TO response: %s\n", buffer);

  strcpy(buffer, "DATA\r\n");
  len = strlen(buffer);
  send(sock, buffer, len, 0);
  recv(sock, buffer, sizeof(buffer), 0);
  printf("DATA response: %s\n", buffer);

  strcpy(buffer, "Subject: Test email\r\n\r\nThis is a test email.\r\n");
  len = strlen(buffer);
  send(sock, buffer, len, 0);

  strcpy(buffer, ".\r\n");
  len = strlen(buffer);
  send(sock, buffer, len, 0);
  recv(sock, buffer, sizeof(buffer), 0);
  printf("DATA response: %s\n", buffer);

  strcpy(buffer, "QUIT\r\n");
  len = strlen(buffer);
  send(sock, buffer, len, 0);
  recv(sock, buffer, sizeof(buffer), 0);
  printf("QUIT response: %s\n", buffer);

  close(sock);

  return 0;
}