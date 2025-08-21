//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

// Function to send email
int send_email(char *smtp_server, char *smtp_port, char *sender_email, char *sender_password, char *recipient_email, char *subject, char *message) {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return -1;
  }

  // Connect to the SMTP server
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(atoi(smtp_port));
  servaddr.sin_addr.s_addr = inet_addr(smtp_server);
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    close(sockfd);
    return -1;
  }

  // Receive the welcome message
  char buffer[1024];
  int n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n <= 0) {
    perror("recv");
    close(sockfd);
    return -1;
  }

  // Send the HELO command
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "HELO %s\r\n", "localhost");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sockfd);
    return -1;
  }

  // Receive the HELO response
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n <= 0) {
    perror("recv");
    close(sockfd);
    return -1;
  }

  // Send the AUTH LOGIN command
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "AUTH LOGIN\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sockfd);
    return -1;
  }

  // Receive the AUTH LOGIN response
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n <= 0) {
    perror("recv");
    close(sockfd);
    return -1;
  }

  // Send the sender email address
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "%s\r\n", sender_email);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sockfd);
    return -1;
  }

  // Receive the sender email address response
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n <= 0) {
    perror("recv");
    close(sockfd);
    return -1;
  }

  // Send the sender password
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "%s\r\n", sender_password);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sockfd);
    return -1;
  }

  // Receive the sender password response
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n <= 0) {
    perror("recv");
    close(sockfd);
    return -1;
  }

  // Send the MAIL FROM command
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "MAIL FROM: <%s>\r\n", sender_email);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sockfd);
    return -1;
  }

  // Receive the MAIL FROM response
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n <= 0) {
    perror("recv");
    close(sockfd);
    return -1;
  }

  // Send the RCPT TO command
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "RCPT TO: <%s>\r\n", recipient_email);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sockfd);
    return -1;
  }

  // Receive the RCPT TO response
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n <= 0) {
    perror("recv");
    close(sockfd);
    return -1;
  }

  // Send the DATA command
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sockfd);
    return -1;
  }

  // Receive the DATA response
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n <= 0) {
    perror("recv");
    close(sockfd);
    return -1;
  }

  // Send the email subject
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "Subject: %s\r\n\r\n", subject);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sockfd);
    return -1;
  }

  // Send the email message
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, message);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sockfd);
    return -1;
  }

  // Send the dot (.) to indicate the end of the message
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, ".\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    close(sockfd);
    return -1;
  }

  // Receive the QUIT response
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n <= 0) {
    perror("recv");
    close(sockfd);
    return -1;
  }

  // Close the socket
  close(sockfd);

  return 0;
}

int main() {
  // Set the SMTP server, port, sender email, sender password, recipient email, subject, and message
  char *smtp_server = "smtp.gmail.com";
  char *smtp_port = "587";
  char *sender_email = "myemail@gmail.com";
  char *sender_password = "mypassword";
  char *recipient_email = "youremail@gmail.com";
  char *subject = "Hello World!";
  char *message = "This is a test email.";

  // Send the email
  int result = send_email(smtp_server, smtp_port, sender_email, sender_password, recipient_email, subject, message);
  if (result == 0) {
    printf("Email sent successfully!\n");
  } else {
    printf("Error sending email!\n");
  }

  return 0;
}