//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <resolv.h>
#include <string.h>

// Function to handle mail sending function
void send_mail(char *recipient, char *subject, char *body) {
  // Open a socket
  int sock = socket(PF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(1);
  }

  // Get the server address
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  server_addr.sin_port = htons(25);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect() failed");
    exit(1);
  }

  // Send the HELO command
  char helo[1024];
  sprintf(helo, "HELO decentralized.com\r\n");
  if (send(sock, helo, strlen(helo), 0) < 0) {
    perror("send() failed");
    exit(1);
  }

  // Send the MAIL FROM command
  char mail_from[1024];
  sprintf(mail_from, "MAIL FROM: <sender@decentralized.com>\r\n");
  if (send(sock, mail_from, strlen(mail_from), 0) < 0) {
    perror("send() failed");
    exit(1);
  }

  // Send the RCPT TO command
  char rcpt_to[1024];
  sprintf(rcpt_to, "RCPT TO: <%s>\r\n", recipient);
  if (send(sock, rcpt_to, strlen(rcpt_to), 0) < 0) {
    perror("send() failed");
    exit(1);
  }

  // Send the DATA command
  char data[1024];
  sprintf(data, "DATA\r\n");
  if (send(sock, data, strlen(data), 0) < 0) {
    perror("send() failed");
    exit(1);
  }

  // Send the subject
  char subject_line[1024];
  sprintf(subject_line, "Subject: %s\r\n", subject);
  if (send(sock, subject_line, strlen(subject_line), 0) < 0) {
    perror("send() failed");
    exit(1);
  }

  // Send the body
  if (send(sock, body, strlen(body), 0) < 0) {
    perror("send() failed");
    exit(1);
  }

  // Send the dot to indicate the end of the message
  char dot[1024];
  sprintf(dot, ".\r\n");
  if (send(sock, dot, strlen(dot), 0) < 0) {
    perror("send() failed");
    exit(1);
  }

  // Send the QUIT command
  char quit[1024];
  sprintf(quit, "QUIT\r\n");
  if (send(sock, quit, strlen(quit), 0) < 0) {
    perror("send() failed");
    exit(1);
  }

  // Close the socket
  close(sock);
}

// Main function
int main() {
  // Send a test email
  send_mail("receiver@decentralized.com", "Test email", "This is a test email sent from a decentralized email client.");

  return 0;
}