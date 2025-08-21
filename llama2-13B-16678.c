//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define HOST "smtp.gmail.com"

// Function to send email
void send_email(const char* to, const char* subject, const char* body) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the socket address
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, HOST, &server_addr.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("connection failed");
    exit(EXIT_FAILURE);
  }

  // Send the email
  char message[1024];
  sprintf(message, "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s",
      "your_email@example.com", to, subject, body);
  send(sock, message, strlen(message), 0);

  // Close the socket
  close(sock);
}

int main(void) {
  // Get the email details from the user
  printf("Enter the recipient's email address: ");
  char to[100];
  fgets(to, 100, stdin);
  printf("Enter the email subject: ");
  char subject[100];
  fgets(subject, 100, stdin);
  printf("Enter the email body: ");
  char body[100];
  fgets(body, 100, stdin);

  // Send the email
  send_email(to, subject, body);

  return 0;
}