//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_THREADS 4
#define MAX_EMAIL_LENGTH 100

typedef struct {
  char *email;
  int score;
} email_t;

// Thread function to check if an email is spam
void *check_email(void *arg) {
  email_t *email = (email_t *)arg;
  int spam_score = 0;

  // Check if the email contains certain keywords
  char *keywords[] = {"viagra", "free money", "make money fast"};
  for (int i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
    if (strstr(email->email, keywords[i]) != NULL) {
      spam_score += 5;
    }
  }

  // Check if the email contains certain phrases
  char *phrases[] = {"click here", "unsubscribe", "limited time offer"};
  for (int i = 0; i < sizeof(phrases) / sizeof(char *); i++) {
    if (strstr(email->email, phrases[i]) != NULL) {
      spam_score += 3;
    }
  }

  // Check if the email comes from a suspicious domain
  char *suspicious_domains[] = {"@spam.com", "@phishing.com", "@malware.com"};
  for (int i = 0; i < sizeof(suspicious_domains) / sizeof(char *); i++) {
    if (strstr(email->email, suspicious_domains[i]) != NULL) {
      spam_score += 10;
    }
  }

  // Set the spam score
  email->score = spam_score;

  return NULL;
}

int main() {
  // Create an array of emails to check
  email_t emails[] = {
      {"example@gmail.com", 0},
      {"spam@spam.com", 0},
      {"phishing@phishing.com", 0},
      {"malware@malware.com", 0},
  };

  // Create a thread pool
  pthread_t threads[MAX_THREADS];

  // Create threads to check the emails
  for (int i = 0; i < sizeof(emails) / sizeof(email_t); i++) {
    pthread_create(&threads[i], NULL, check_email, &emails[i]);
  }

  // Join the threads
  for (int i = 0; i < sizeof(emails) / sizeof(email_t); i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the results
  for (int i = 0; i < sizeof(emails) / sizeof(email_t); i++) {
    printf("Email: %s\n", emails[i].email);
    printf("Spam score: %d\n", emails[i].score);
    printf("\n");
  }

  return 0;
}