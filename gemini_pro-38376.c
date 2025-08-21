//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>

#define MAX_EMAIL_SIZE 1024

// Function to send an email
int send_email(char *smtp_server, int port, char *sender, char *recipient, char *subject, char *body) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return -1;
  }

  // Connect to the SMTP server
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  if (inet_pton(AF_INET, smtp_server, &addr.sin_addr) <= 0) {
    perror("inet_pton");
    close(sock);
    return -1;
  }

  if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("connect");
    close(sock);
    return -1;
  }

  // Say hello to the SMTP server
  char recv_buffer[MAX_EMAIL_SIZE];
  if (recv(sock, recv_buffer, sizeof(recv_buffer), 0) < 0) {
    perror("recv");
    close(sock);
    return -1;
  }

  if (strstr(recv_buffer, "220") == NULL) {
    printf("Error: SMTP server did not respond with a 220 greeting.\n");
    close(sock);
    return -1;
  }

  // Send the HELO command
  char helo_command[MAX_EMAIL_SIZE];
  snprintf(helo_command, sizeof(helo_command), "HELO %s\r\n", "localhost");
  if (send(sock, helo_command, strlen(helo_command), 0) < 0) {
    perror("send");
    close(sock);
    return -1;
  }

  if (recv(sock, recv_buffer, sizeof(recv_buffer), 0) < 0) {
    perror("recv");
    close(sock);
    return -1;
  }

  if (strstr(recv_buffer, "250") == NULL) {
    printf("Error: SMTP server did not respond with a 250 OK after HELO.\n");
    close(sock);
    return -1;
  }

  // Send the MAIL FROM command
  char mail_from_command[MAX_EMAIL_SIZE];
  snprintf(mail_from_command, sizeof(mail_from_command), "MAIL FROM: <%s>\r\n", sender);
  if (send(sock, mail_from_command, strlen(mail_from_command), 0) < 0) {
    perror("send");
    close(sock);
    return -1;
  }

  if (recv(sock, recv_buffer, sizeof(recv_buffer), 0) < 0) {
    perror("recv");
    close(sock);
    return -1;
  }

  if (strstr(recv_buffer, "250") == NULL) {
    printf("Error: SMTP server did not respond with a 250 OK after MAIL FROM.\n");
    close(sock);
    return -1;
  }

  // Send the RCPT TO command
  char rcpt_to_command[MAX_EMAIL_SIZE];
  snprintf(rcpt_to_command, sizeof(rcpt_to_command), "RCPT TO: <%s>\r\n", recipient);
  if (send(sock, rcpt_to_command, strlen(rcpt_to_command), 0) < 0) {
    perror("send");
    close(sock);
    return -1;
  }

  if (recv(sock, recv_buffer, sizeof(recv_buffer), 0) < 0) {
    perror("recv");
    close(sock);
    return -1;
  }

  if (strstr(recv_buffer, "250") == NULL) {
    printf("Error: SMTP server did not respond with a 250 OK after RCPT TO.\n");
    close(sock);
    return -1;
  }

  // Send the DATA command
  char data_command[MAX_EMAIL_SIZE];
  strcpy(data_command, "DATA\r\n");
  if (send(sock, data_command, strlen(data_command), 0) < 0) {
    perror("send");
    close(sock);
    return -1;
  }

  if (recv(sock, recv_buffer, sizeof(recv_buffer), 0) < 0) {
    perror("recv");
    close(sock);
    return -1;
  }

  if (strstr(recv_buffer, "354") == NULL) {
    printf("Error: SMTP server did not respond with a 354 Start Mail Input after DATA.\n");
    close(sock);
    return -1;
  }

  // Send the email body
  char email_body[MAX_EMAIL_SIZE];
  snprintf(email_body, sizeof(email_body), "From: %s\nTo: %s\nSubject: %s\n\n%s\n", sender, recipient, subject, body);
  if (send(sock, email_body, strlen(email_body), 0) < 0) {
    perror("send");
    close(sock);
    return -1;
  }

  // Send the end of the email
  char end_of_email[MAX_EMAIL_SIZE];
  strcpy(end_of_email, "\r\n.\r\n");
  if (send(sock, end_of_email, strlen(end_of_email), 0) < 0) {
    perror("send");
    close(sock);
    return -1;
  }

  // Receive the response from the SMTP server
  if (recv(sock, recv_buffer, sizeof(recv_buffer), 0) < 0) {
    perror("recv");
    close(sock);
    return -1;
  }

  if (strstr(recv_buffer, "250") == NULL) {
    printf("Error: SMTP server did not respond with a 250 OK after sending the email body.\n");
    close(sock);
    return -1;
  }

  // Close the socket
  close(sock);

  return 0;
}

// Main function
int main() {
  // Set the SMTP server, port, sender, recipient, subject, and body
  char *smtp_server = "localhost";
  int port = 25;
  char *sender = "sender@example.com";
  char *recipient = "recipient@example.com";
  char *subject = "This is a test email.";
  char *body = "This is the body of the test email.";

  // Send the email
  if (send_email(smtp_server, port, sender, recipient, subject, body) < 0) {
    printf("Error: Failed to send email.\n");
    return -1;
  }

  return 0;
}