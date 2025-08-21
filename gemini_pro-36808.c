//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <curl/easy.h>

#define MAIL_HOST "imap.example.com"
#define MAIL_PORT 993
#define MAIL_USER "sherlock.holmes"
#define MAIL_PASS "elementary, my dear Watson"

static size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userp)
{
  FILE *fp = (FILE*)userp;
  size_t written = fwrite(ptr, size, nmemb, fp);
  return written;
}

int main(void)
{
  CURL *curl;
  CURLcode res;
  FILE *fp;

  // Initialize the curl session
  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "curl_easy_init() failed\n");
    return -1;
  }

  // Set the host, port, user, and password
  curl_easy_setopt(curl, CURLOPT_URL, MAIL_HOST);
  curl_easy_setopt(curl, CURLOPT_PORT, MAIL_PORT);
  curl_easy_setopt(curl, CURLOPT_USERPWD, MAIL_USER ":" MAIL_PASS);

  // Set the write callback
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

  // Open the file to write to
  fp = fopen("mail.txt", "wb");
  if (!fp) {
    fprintf(stderr, "fopen() failed\n");
    curl_easy_cleanup(curl);
    return -1;
  }
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

  // Set the IMAP commands
  char *cmds[] = {
    "CAPABILITY",
    "LOGIN " MAIL_USER " " MAIL_PASS,
    "SELECT INBOX",
    "FETCH 1:10 (FLAGS BODY[1])",
    "LOGOUT"
  };

  // Send the IMAP commands
  for (int i = 0; i < sizeof(cmds) / sizeof(char*); i++) {
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
      fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
      curl_easy_cleanup(curl);
      fclose(fp);
      return -1;
    }
  }

  // Close the file
  fclose(fp);

  // Cleanup the curl session
  curl_easy_cleanup(curl);

  return 0;
}