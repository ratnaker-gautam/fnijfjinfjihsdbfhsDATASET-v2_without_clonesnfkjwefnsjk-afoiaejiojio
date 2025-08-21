//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Flag to indicate if the email is spam
int is_spam = 0;

// Function to check if the subject line contains certain spam keywords
int check_subject(char *subject) {
  // Define an array of common spam keywords
  char *spam_keywords[] = {"FREE", "URGENT", "LIMITED TIME OFFER", "EARN MONEY", "WIN A PRIZE"};

  // Iterate through the array of keywords and check if any of them are present in the subject line
  for (int i = 0; i < 5; i++) {
    if (strstr(subject, spam_keywords[i]) != NULL) {
      return 1;
    }
  }

  // If none of the keywords are found, return 0
  return 0;
}

// Function to check if the email body contains certain spam phrases
int check_body(char *body) {
  // Define an array of common spam phrases
  char *spam_phrases[] = {"Click here to unsubscribe", "Please visit our website", "This offer is only available for a limited time", "You have been selected to receive a prize"};

  // Iterate through the array of phrases and check if any of them are present in the email body
  for (int i = 0; i < 4; i++) {
    if (strstr(body, spam_phrases[i]) != NULL) {
      return 1;
    }
  }

  // If none of the phrases are found, return 0
  return 0;
}

// Function to check if the email has certain spammy characteristics
int check_characteristics(char *email) {
  // Check if the email is from a known spam domain
  char *spam_domains[] = {"@spam.com", "@junkmail.com", "@scam.net"};

  // Iterate through the array of domains and check if the email address contains any of them
  for (int i = 0; i < 3; i++) {
    if (strstr(email, spam_domains[i]) != NULL) {
      return 1;
    }
  }

  // Check if the email address is in an unusual format
  if (strstr(email, "@") == NULL || strstr(email, ".") == NULL) {
    return 1;
  }

  // If none of the spammy characteristics are found, return 0
  return 0;
}

// Function to determine if the email is spam
int is_spam_email(char *email, char *subject, char *body) {
  // Check if the subject line contains spam keywords
  if (check_subject(subject)) {
    is_spam = 1;
  }

  // Check if the email body contains spam phrases
  if (check_body(body)) {
    is_spam = 1;
  }

  // Check if the email has certain spammy characteristics
  if (check_characteristics(email)) {
    is_spam = 1;
  }

  // Return the spam flag
  return is_spam;
}

// Function to test the spam detection system
void test_spam_detection() {
  // Define some test emails
  char *emails[] = {
    "test@example.com",
    "spam@spam.com",
    "legit@business.com",
    "scam@scam.net",
    "info@nonprofit.org",
  };

  char *subjects[] = {
    "Hello from Example",
    "FREE MONEY!!!",
    "Important Update",
    "WIN A PRIZE",
    "Donation Request",
  };

  char *bodies[] = {
    "This is a test email from Example.",
    "Click here to claim your FREE money!",
    "Please visit our website for more information.",
    "You have been selected to receive a prize!",
    "We are a non-profit organization seeking donations.",
  };

  // Test each email
  for (int i = 0; i < 5; i++) {
    is_spam = is_spam_email(emails[i], subjects[i], bodies[i]);

    // Print the results
    printf("Email: %s\n", emails[i]);
    printf("Subject: %s\n", subjects[i]);
    printf("Body: %s\n", bodies[i]);

    if (is_spam) {
      printf("Result: Spam\n\n");
    } else {
      printf("Result: Not spam\n\n");
    }
  }
}

int main() {
  // Test the spam detection system
  test_spam_detection();

  return 0;
}