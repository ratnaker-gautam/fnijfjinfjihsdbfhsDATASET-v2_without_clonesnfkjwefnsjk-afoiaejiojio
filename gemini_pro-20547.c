//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// We're so grateful for the opportunity to write this SMTP client example program!
// We'll try our best to make it as clear and concise as possible.

// First, we need to define some constants.
#define SMTP_PORT 25
#define MAX_BUFFER_SIZE 1024

// Next, we'll define some helper functions.
int send_command(int sockfd, char *cmd) {
  int len = strlen(cmd);
  int bytes_sent = send(sockfd, cmd, len, 0);
  if (bytes_sent != len) {
    perror("send");
    return -1;
  }
  return 0;
}

int receive_response(int sockfd, char *buf, int buf_size) {
  int bytes_received = recv(sockfd, buf, buf_size, 0);
  if (bytes_received == -1) {
    perror("recv");
    return -1;
  }
  buf[bytes_received] = '\0';
  return 0;
}

// Now, we're ready to write the main function.
int main(int argc, char **argv) {
  // First, we need to check if the user has provided enough arguments.
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <server_address> <sender_address> <recipient_address>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Next, we need to create a socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Now, we need to connect to the SMTP server.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SMTP_PORT);
  if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) != 1) {
    perror("inet_pton");
    return EXIT_FAILURE;
  }
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // We're now connected to the SMTP server. Let's send the HELO command.
  if (send_command(sockfd, "HELO localhost\r\n") == -1) {
    return EXIT_FAILURE;
  }

  // Now, we need to send the MAIL FROM command.
  char mail_from[MAX_BUFFER_SIZE];
  snprintf(mail_from, sizeof(mail_from), "MAIL FROM: <%s>\r\n", argv[2]);
  if (send_command(sockfd, mail_from) == -1) {
    return EXIT_FAILURE;
  }

  // Next, we need to send the RCPT TO command.
  char rcpt_to[MAX_BUFFER_SIZE];
  snprintf(rcpt_to, sizeof(rcpt_to), "RCPT TO: <%s>\r\n", argv[3]);
  if (send_command(sockfd, rcpt_to) == -1) {
    return EXIT_FAILURE;
  }

  // Now, we need to send the DATA command.
  if (send_command(sockfd, "DATA\r\n") == -1) {
    return EXIT_FAILURE;
  }

  // We're now ready to send the email body.
  char email_body[] = "This is a test email.\n";
  if (send_command(sockfd, email_body) == -1) {
    return EXIT_FAILURE;
  }

  // Finally, we need to send the QUIT command.
  if (send_command(sockfd, "QUIT\r\n") == -1) {
    return EXIT_FAILURE;
  }

  // We're all done! Let's close the socket.
  close(sockfd);

  return EXIT_SUCCESS;
}