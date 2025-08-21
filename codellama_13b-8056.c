//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_LEN 256
#define LOG_FILE "log.txt"

typedef struct {
  char ip_address[16];
  char user_name[32];
  char password[32];
} login_info;

typedef struct {
  login_info login;
  char timestamp[32];
  char log_message[256];
} log_entry;

void write_log(log_entry entry) {
  FILE *fp = fopen(LOG_FILE, "a");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }
  fprintf(fp, "%s %s %s %s\n", entry.login.ip_address, entry.login.user_name,
                              entry.login.password, entry.timestamp);
  fclose(fp);
}

void check_log(log_entry entry) {
  FILE *fp = fopen(LOG_FILE, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }
  char line[MAX_LOG_LEN];
  while (fgets(line, MAX_LOG_LEN, fp) != NULL) {
    char *ip = strtok(line, " ");
    char *user = strtok(NULL, " ");
    char *password = strtok(NULL, " ");
    if (strcmp(ip, entry.login.ip_address) == 0 &&
        strcmp(user, entry.login.user_name) == 0 &&
        strcmp(password, entry.login.password) == 0) {
      fprintf(stderr, "Possible intrusion detected\n");
      exit(1);
    }
  }
  fclose(fp);
}

int main(int argc, char *argv[]) {
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <ip> <user> <password>\n", argv[0]);
    exit(1);
  }
  log_entry entry;
  strcpy(entry.login.ip_address, argv[1]);
  strcpy(entry.login.user_name, argv[2]);
  strcpy(entry.login.password, argv[3]);
  time_t t = time(NULL);
  strftime(entry.timestamp, 32, "%d/%m/%Y %H:%M:%S", localtime(&t));
  write_log(entry);
  check_log(entry);
  return 0;
}