//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// Constants
#define PORT 25
#define MAX_BUFFER_SIZE 1024

// Prototypes
int create_socket();
int connect_to_server(int socket_fd, char* server_ip);
int send_email(int socket_fd, char* sender, char* recipient, char* subject, char* body);
int close_socket(int socket_fd);

// Main function
int main() {
  // Create a socket
  int socket_fd = create_socket();
  if (socket_fd == -1) {
    perror("Error creating socket");
    exit(1);
  }

  // Connect to the server
  char* server_ip = "127.0.0.1";
  int connect_status = connect_to_server(socket_fd, server_ip);
  if (connect_status == -1) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send an email
  char* sender = "example@example.com";
  char* recipient = "example2@example.com";
  char* subject = "Hello from C";
  char* body = "This is a test email sent from a C program.";
  int send_status = send_email(socket_fd, sender, recipient, subject, body);
  if (send_status == -1) {
    perror("Error sending email");
    exit(1);
  }

  // Close the socket
  int close_status = close_socket(socket_fd);
  if (close_status == -1) {
    perror("Error closing socket");
    exit(1);
  }

  return 0;
}

// Function to create a socket
int create_socket() {
  int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd == -1) {
    return -1;
  }

  return socket_fd;
}

// Function to connect to the server
int connect_to_server(int socket_fd, char* server_ip) {
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(server_ip);

  int connect_status = connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (connect_status == -1) {
    return -1;
  }

  return 0;
}

// Function to send an email
int send_email(int socket_fd, char* sender, char* recipient, char* subject, char* body) {
  // Send the HELO command
  char helo_command[MAX_BUFFER_SIZE];
  sprintf(helo_command, "HELO example.com\r\n");
  int helo_status = send(socket_fd, helo_command, strlen(helo_command), 0);
  if (helo_status == -1) {
    return -1;
  }

  // Send the MAIL FROM command
  char mail_from_command[MAX_BUFFER_SIZE];
  sprintf(mail_from_command, "MAIL FROM: <%s>\r\n", sender);
  int mail_from_status = send(socket_fd, mail_from_command, strlen(mail_from_command), 0);
  if (mail_from_status == -1) {
    return -1;
  }

  // Send the RCPT TO command
  char rcpt_to_command[MAX_BUFFER_SIZE];
  sprintf(rcpt_to_command, "RCPT TO: <%s>\r\n", recipient);
  int rcpt_to_status = send(socket_fd, rcpt_to_command, strlen(rcpt_to_command), 0);
  if (rcpt_to_status == -1) {
    return -1;
  }

  // Send the DATA command
  char data_command[MAX_BUFFER_SIZE];
  sprintf(data_command, "DATA\r\n");
  int data_status = send(socket_fd, data_command, strlen(data_command), 0);
  if (data_status == -1) {
    return -1;
  }

  // Send the email headers
  char headers[MAX_BUFFER_SIZE];
  sprintf(headers, "From: <%s>\r\n", sender);
  sprintf(headers, "%sTo: <%s>\r\n", headers, recipient);
  sprintf(headers, "%sSubject: %s\r\n", headers, subject);
  sprintf(headers, "%s\r\n", headers);
  int headers_status = send(socket_fd, headers, strlen(headers), 0);
  if (headers_status == -1) {
    return -1;
  }

  // Send the email body
  int body_status = send(socket_fd, body, strlen(body), 0);
  if (body_status == -1) {
    return -1;
  }

  // Send the period (.) to indicate the end of the email
  char period[MAX_BUFFER_SIZE];
  sprintf(period, ".\r\n");
  int period_status = send(socket_fd, period, strlen(period), 0);
  if (period_status == -1) {
    return -1;
  }

  return 0;
}

// Function to close the socket
int close_socket(int socket_fd) {
  int close_status = close(socket_fd);
  if (close_status == -1) {
    return -1;
  }

  return 0;
}