//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: shape shifting
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <ctype.h>
  #include <time.h>

  #define MAX_EMAILS 100
  #define MAX_EMAIL_LEN 1000

  typedef struct {
    char email[MAX_EMAIL_LEN];
    char name[MAX_EMAIL_LEN];
    char subject[MAX_EMAIL_LEN];
    char body[MAX_EMAIL_LEN];
  } Email;

  Email emails[MAX_EMAILS];

  int num_emails = 0;

  void add_email(char* email, char* name, char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
      printf("Error: mailing list is full\n");
      return;
    }
    strcpy(emails[num_emails].email, email);
    strcpy(emails[num_emails].name, name);
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    num_emails++;
  }

  void delete_email(int index) {
    if (index < 0 || index >= num_emails) {
      printf("Error: invalid index\n");
      return;
    }
    for (int i = index; i < num_emails - 1; i++) {
      emails[i] = emails[i + 1];
    }
    num_emails--;
  }

  void send_email(int index) {
    if (index < 0 || index >= num_emails) {
      printf("Error: invalid index\n");
      return;
    }
    printf("Sending email to %s...\n", emails[index].email);
    printf("Subject: %s\n", emails[index].subject);
    printf("Body: %s\n", emails[index].body);
  }

  int main() {
    add_email("john.doe@example.com", "John Doe", "Hello", "Hi John, how are you?");
    add_email("jane.doe@example.com", "Jane Doe", "Hi", "Hi Jane, I hope you're doing well.");
    add_email("jim.doe@example.com", "Jim Doe", "Bye", "Bye Jim, take care.");
    delete_email(1);
    send_email(0);
    send_email(2);
    return 0;
  }