//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// What the... Socket functions?
int sockfd;
struct sockaddr_in servaddr;

// Send email, like a boss!
void send_email(char *to, char *from, char *subject, char *body) {
  char request[1024];
  sprintf(request, "EHLO localhost\nMAIL FROM: %s\nRCPT TO: %s\nDATA\nSubject: %s\n\n%s\n.\nQUIT\n", from, to, subject, body);

  // Send the email, yo!
  write(sockfd, request, strlen(request));
}

// Oy! Connect to the mail server!
int connect_to_server(char *ip, int port) {
  // Holy guacamole! Socket time!
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Server details? Say no more!
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(port);

  // IP address? Piece of cake!
  if (inet_pton(AF_INET, ip, &servaddr.sin_addr) <= 0) {
    perror("Invalid IP address");
    exit(1);
  }

  // Connect, baby, connect!
  if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
    perror("Connection failed");
    exit(1);
  }

  // Woah! We're connected!
  return sockfd;
}

// Main, main, glorious main!
int main() {
  char to[] = "receiver@example.com";
  char from[] = "sender@example.com";
  char subject[] = "Holy Email, Batman!";
  char body[] = "Prepare yourself for an email extravaganza!";

  // Connect to the mail server, like a ninja!
  sockfd = connect_to_server("127.0.0.1", 25);

  // Send the email, like a true Jedi!
  send_email(to, from, subject, body);

  // Close the connection, with style!
  close(sockfd);

  // Voila! Email sent!
  printf("Email sent! Prepare for greatness!\n");

  return 0;
}