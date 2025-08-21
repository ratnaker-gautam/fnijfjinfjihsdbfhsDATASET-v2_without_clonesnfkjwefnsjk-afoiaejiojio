//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: Ada Lovelace
/* This program demonstrates how to send an email using the SMTP protocol. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
  /* First, we need to connect to the SMTP server. */
  FILE *smtp_connection;
  char smtp_server[] = "mail.example.com";
  char username[] = "your_username";
  char password[] = "your_password";

  /* We use the system call to create a pipe and connect it to the SMTP server. */
  if ((smtp_connection = popen("telnet %s 25", "r")) == NULL) {
    perror("Could not connect to SMTP server");
    exit(1);
  }

  /* Next, we need to send the HELO command to the server. */
  fprintf(smtp_connection, "HELO %s\n", username);
  fflush(smtp_connection);

  /* Now, we can send the MAIL FROM command. */
  fprintf(smtp_connection, "MAIL FROM: %s@%s\n", username, smtp_server);
  fflush(smtp_connection);

  /* Finally, we can send the RCPT TO command to specify the recipient. */
  fprintf(smtp_connection, "RCPT TO: %s\n", username);
  fflush(smtp_connection);

  /* Now, we can send the DATA command to start the email body. */
  fprintf(smtp_connection, "DATA\n");
  fflush(smtp_connection);

  /* We can send the message body here. */
  fprintf(smtp_connection, "Subject: Hello, World!\n\nThis is my first email.\n");
  fflush(smtp_connection);

  /* Now, we need to send the QUIT command to close the connection. */
  fprintf(smtp_connection, "QUIT\n");
  fflush(smtp_connection);

  /* Finally, we can check if the program was successful or not. */
  if (pclose(smtp_connection) == 0) {
    printf("Email sent successfully!\n");
  } else {
    printf("Error sending email\n");
  }

  return 0;
}