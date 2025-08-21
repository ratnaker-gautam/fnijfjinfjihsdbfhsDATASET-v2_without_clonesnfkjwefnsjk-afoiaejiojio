//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
  // Let's pretend we're sending an email from our trusty old laptop to the mysterious recipient@example.com
  char *sender = "sender@mylaptop.com";
  char *recipient = "recipient@example.com";

  // Time to set up our virtual post office!
  int sockfd = socket(AF_INET, SOCK_STREAM, 0); // Open the mailbox
  struct sockaddr_in server_addr; // The address of the post office
  server_addr.sin_family = AF_INET; // Using IPv4, the standard protocol for internet communication
  server_addr.sin_port = htons(25); // Port 25 is the designated port for sending emails
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Let's send the email to our own computer for now

  // Knock, knock! Let's connect to the post office
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Hello, post office! We're ready to send an email
  char buffer[4096];
  sprintf(buffer, "HELO mylaptop.com\r\n"); // Introduce ourselves to the post office
  send(sockfd, buffer, strlen(buffer), 0); // Send the introduction

  // Now, let's tell the post office who's sending the email
  sprintf(buffer, "MAIL FROM: %s\r\n", sender);
  send(sockfd, buffer, strlen(buffer), 0); // Sender's address goes here

  // Next, we need to specify who's going to receive the email
  sprintf(buffer, "RCPT TO: %s\r\n", recipient);
  send(sockfd, buffer, strlen(buffer), 0); // Recipient's address goes here

  // Alright, it's time to write the email!
  sprintf(buffer, "DATA\r\n");
  send(sockfd, buffer, strlen(buffer), 0); // Let the post office know we're about to send the email

  // Let's put our email into words
  char email_body[] = "Hello from my trusty old laptop! This is a test email.";
  send(sockfd, email_body, strlen(email_body), 0); // Send the email body

  // We've finished writing the email. Time to seal the envelope.
  sprintf(buffer, "\r\n.\r\n");
  send(sockfd, buffer, strlen(buffer), 0); // End of the email

  // Mission accomplished! The email has been sent.
  sprintf(buffer, "QUIT\r\n");
  send(sockfd, buffer, strlen(buffer), 0); // Say goodbye to the post office

  close(sockfd); // Close the mailbox

  printf("Email sent successfully!\n"); // Let's give ourselves a pat on the back

  return 0;
}