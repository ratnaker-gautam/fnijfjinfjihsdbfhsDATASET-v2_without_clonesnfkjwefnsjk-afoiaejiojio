//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

int main() {
  // Hey there, curious coder! Welcome to the world of IMAP clients!
  // Let's have some fun playing with email, shall we?

  // First, let's set up a connection to our mail server.
  int sockfd;
  struct sockaddr_in serv_addr;
  char server_ip[] = "127.0.0.1"; // Replace with your server's IP
  int port = 143;                // The standard IMAP port

  // Whoa, there's our socket!
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    printf("Ouch! Socket creation failed. Bummer!\n");
    return -1;
  }

  // Now, let's fill in the server's details.
  bzero((char *)&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr(server_ip);
  serv_addr.sin_port = htons(port);

  // Let's connect to the server and say hello!
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    printf("Oops! Connection failed. Try again!\n");
    return -1;
  }

  // Alright, we're connected! Let's exchange some greetings.
  char recv_buffer[1024];
  bzero(recv_buffer, sizeof(recv_buffer));
  read(sockfd, recv_buffer, sizeof(recv_buffer));
  printf("Server says: %s\n", recv_buffer);

  // Time to identify ourselves as an IMAP client.
  char send_buffer[1024] = "A001 CAPABILITY\r\n";
  send(sockfd, send_buffer, strlen(send_buffer), 0);

  // Let's see what capabilities the server supports.
  bzero(recv_buffer, sizeof(recv_buffer));
  read(sockfd, recv_buffer, sizeof(recv_buffer));
  printf("Server capabilities: %s\n", recv_buffer);

  // Now, let's log in with our credentials.
  char username[] = "admin";
  char password[] = "secret";

  sprintf(send_buffer, "A002 LOGIN %s %s\r\n", username, password);
  send(sockfd, send_buffer, strlen(send_buffer), 0);

  // Did we log in successfully?
  bzero(recv_buffer, sizeof(recv_buffer));
  read(sockfd, recv_buffer, sizeof(recv_buffer));
  printf("Login response: %s\n", recv_buffer);

  // Let's list the mailboxes.
  sprintf(send_buffer, "A003 LIST \"\" *\r\n");
  send(sockfd, send_buffer, strlen(send_buffer), 0);

  // Here comes the list of mailboxes!
  bzero(recv_buffer, sizeof(recv_buffer));
  read(sockfd, recv_buffer, sizeof(recv_buffer));
  printf("Mailboxes: %s\n", recv_buffer);

  // Now, let's open a mailbox.
  char mailbox_name[] = "Inbox";
  sprintf(send_buffer, "A004 SELECT %s\r\n", mailbox_name);
  send(sockfd, send_buffer, strlen(send_buffer), 0);

  // Got the messages in the mailbox?
  bzero(recv_buffer, sizeof(recv_buffer));
  read(sockfd, recv_buffer, sizeof(recv_buffer));
  printf("Messages in %s: %s\n", mailbox_name, recv_buffer);

  // Let's grab the first message's headers.
  sprintf(send_buffer, "A005 FETCH 1 (FLAGS)\r\n");
  send(sockfd, send_buffer, strlen(send_buffer), 0);

  // Here come the message headers!
  bzero(recv_buffer, sizeof(recv_buffer));
  read(sockfd, recv_buffer, sizeof(recv_buffer));
  printf("Message headers: %s\n", recv_buffer);

  // Time to quit and say farewell to the server.
  sprintf(send_buffer, "A006 LOGOUT\r\n");
  send(sockfd, send_buffer, strlen(send_buffer), 0);

  // The server's final response.
  bzero(recv_buffer, sizeof(recv_buffer));
  read(sockfd, recv_buffer, sizeof(recv_buffer));
  printf("Server farewell: %s\n", recv_buffer);

  // All done! We've played with IMAP.
  close(sockfd);
  return 0;
}