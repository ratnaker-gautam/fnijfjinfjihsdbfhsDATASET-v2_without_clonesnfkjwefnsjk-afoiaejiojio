//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define SMTP_PORT 25

int main(int argc, char *argv[]) {
  // Check if the required arguments are provided.
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <sender> <recipient> <message>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Get the sender, recipient, and message from the command line arguments.
  char *sender = argv[1];
  char *recipient = argv[2];
  char *message = argv[3];

  // Get the hostname of the SMTP server.
  char *hostname = "localhost";

  // Create a socket for connecting to the SMTP server.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Connect to the SMTP server.
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SMTP_PORT);
  server_addr.sin_addr.s_addr = inet_addr(hostname);
  if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send the HELO command to the SMTP server.
  char *helo_command = "HELO localhost\r\n";
  if (send(sockfd, helo_command, strlen(helo_command), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  char response[512];
  if (recv(sockfd, response, sizeof(response), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the SMTP server responded with a 250 OK message.
  if (strncmp(response, "250 OK", 6) != 0) {
    fprintf(stderr, "Error: SMTP server did not respond with a 250 OK message.\n");
    return EXIT_FAILURE;
  }

  // Send the MAIL FROM command to the SMTP server.
  char *mail_from_command = "MAIL FROM: <%s>\r\n", sender_address[1024];
  snprintf(sender_address, sizeof(sender_address), mail_from_command, sender);
  if (send(sockfd, sender_address, strlen(sender_address), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  if (recv(sockfd, response, sizeof(response), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the SMTP server responded with a 250 OK message.
  if (strncmp(response, "250 OK", 6) != 0) {
    fprintf(stderr, "Error: SMTP server did not respond with a 250 OK message.\n");
    return EXIT_FAILURE;
  }

  // Send the RCPT TO command to the SMTP server.
  char *rcpt_to_command = "RCPT TO: <%s>\r\n", recipient_address[1024];
  snprintf(recipient_address, sizeof(recipient_address), rcpt_to_command, recipient);
  if (send(sockfd, recipient_address, strlen(recipient_address), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  if (recv(sockfd, response, sizeof(response), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the SMTP server responded with a 250 OK message.
  if (strncmp(response, "250 OK", 6) != 0) {
    fprintf(stderr, "Error: SMTP server did not respond with a 250 OK message.\n");
    return EXIT_FAILURE;
  }

  // Send the DATA command to the SMTP server.
  char *data_command = "DATA\r\n";
  if (send(sockfd, data_command, strlen(data_command), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  if (recv(sockfd, response, sizeof(response), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the SMTP server responded with a 354 Start mail input message.
  if (strncmp(response, "354 Start mail input", 20) != 0) {
    fprintf(stderr, "Error: SMTP server did not respond with a 354 Start mail input message.\n");
    return EXIT_FAILURE;
  }

  // Send the message to the SMTP server.
  if (send(sockfd, message, strlen(message), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Send the '.' command to the SMTP server to terminate the message.
  char *dot_command = ".\r\n";
  if (send(sockfd, dot_command, strlen(dot_command), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  if (recv(sockfd, response, sizeof(response), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the SMTP server responded with a 250 OK message.
  if (strncmp(response, "250 OK", 6) != 0) {
    fprintf(stderr, "Error: SMTP server did not respond with a 250 OK message.\n");
    return EXIT_FAILURE;
  }

  // Send the QUIT command to the SMTP server.
  char *quit_command = "QUIT\r\n";
  if (send(sockfd, quit_command, strlen(quit_command), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  if (recv(sockfd, response, sizeof(response), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the SMTP server responded with a 221 Bye message.
  if (strncmp(response, "221 Bye", 6) != 0) {
    fprintf(stderr, "Error: SMTP server did not respond with a 221 Bye message.\n");
    return EXIT_FAILURE;
  }

  // Close the socket.
  close(sockfd);

  return EXIT_SUCCESS;
}