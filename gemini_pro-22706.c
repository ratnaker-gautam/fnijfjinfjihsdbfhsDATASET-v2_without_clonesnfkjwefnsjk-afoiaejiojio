//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
  puts("Time to send some happy emails!");

  // Create a socket for the SMTP server
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Connect to the SMTP server
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(25);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return 1;
  }

  // Send the HELO command
  char buffer[1024];
  strcpy(buffer, "HELO my_host\r\n");
  send(sock, buffer, strlen(buffer), 0);
  recv(sock, buffer, sizeof(buffer), 0);

  // Send the MAIL FROM command
  strcpy(buffer, "MAIL FROM: sender@my_host\r\n");
  send(sock, buffer, strlen(buffer), 0);
  recv(sock, buffer, sizeof(buffer), 0);

  // Send the RCPT TO command
  strcpy(buffer, "RCPT TO: recipient@their_host\r\n");
  send(sock, buffer, strlen(buffer), 0);
  recv(sock, buffer, sizeof(buffer), 0);

  // Send the DATA command
  strcpy(buffer, "DATA\r\n");
  send(sock, buffer, strlen(buffer), 0);
  recv(sock, buffer, sizeof(buffer), 0);

  // Send the email body
  char email_body[] = "Subject: Happy Mail!\r\n\r\nHi there,\n\nI hope this email finds you in a cheerful mood! Just wanted to say hello and spread some joy your way. Keep smiling and have a wonderful day!\n\nBest regards,\nYour friendly email sender";
  send(sock, email_body, strlen(email_body), 0);

  // Send the CRLF.CRLF command to end the email
  strcpy(buffer, "\r\n.\r\n");
  send(sock, buffer, strlen(buffer), 0);

  // Send the QUIT command
  strcpy(buffer, "QUIT\r\n");
  send(sock, buffer, strlen(buffer), 0);
  recv(sock, buffer, sizeof(buffer), 0);

  // Close the socket
  close(sock);

  puts("Yay! Your email has been sent. Spread the joy!");

  return 0;
}