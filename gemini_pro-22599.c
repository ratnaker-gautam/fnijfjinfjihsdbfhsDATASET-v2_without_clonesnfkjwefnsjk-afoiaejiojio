//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
  // Get ready to send an email! 🚀
  int sockfd = socket(AF_INET, SOCK_STREAM, 0); // Socket setup like a boss!
  if (sockfd < 0) {
    perror("Socket creation failed:("); // Oops, something went wrong!
    return 1;
  }

  // Destination in sight! 🎯
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr)); // Zero out the address
  serv_addr.sin_family = AF_INET; // IPv4, the standard protocol
  serv_addr.sin_port = htons(25); // SMTP port, the gateway to email delivery
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost, our testing ground

  // Connect the dots! 🔌
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Connection failed:("); // Uh-oh, couldn't reach the destination!
    return 1;
  }

  // SMTP conversation time! 💬
  char buffer[256];
  char *helo = "HELO localhost\r\n"; // Say hello to the server!
  send(sockfd, helo, strlen(helo), 0); // Send our friendly greeting
  recv(sockfd, buffer, 256, 0); // Receive the server's response
  printf("Server: %s", buffer); // Show us what the server has to say

  char *mail_from = "MAIL FROM: <you@example.com>\r\n"; // Set the sender's email address
  send(sockfd, mail_from, strlen(mail_from), 0); // Let the server know who's sending the email
  recv(sockfd, buffer, 256, 0); // Get the server's feedback
  printf("Server: %s", buffer); // See what the server thinks

  char *rcpt_to = "RCPT TO: <recipient@example.com>\r\n"; // Set the recipient's email address
  send(sockfd, rcpt_to, strlen(rcpt_to), 0); // Tell the server who to send the email to
  recv(sockfd, buffer, 256, 0); // Check if the server is on board
  printf("Server: %s", buffer); // Display the server's response

  char *data = "DATA\r\n"; // Time to send the email's content!
  send(sockfd, data, strlen(data), 0); // Let the server know we're starting the email body
  recv(sockfd, buffer, 256, 0); // Wait for the server to say it's ready for the email body
  printf("Server: %s", buffer); // See what the server has to say

  char *email_body = "Subject: Test Email\r\n\r\nThis is a test email sent using a C SMTP client.\r\n"; // Our email's message
  send(sockfd, email_body, strlen(email_body), 0); // Send the email body to the server
  recv(sockfd, buffer, 256, 0); // Get the server's response
  printf("Server: %s", buffer); // Show the server's feedback

  char *quit = "QUIT\r\n"; // Time to say goodbye!
  send(sockfd, quit, strlen(quit), 0); // Tell the server we're done
  recv(sockfd, buffer, 256, 0); // Receive the server's final words
  printf("Server: %s", buffer); // Display the server's farewell

  close(sockfd); // Close the connection, mission accomplished!
  return 0; // Email sent, we're done here!
}