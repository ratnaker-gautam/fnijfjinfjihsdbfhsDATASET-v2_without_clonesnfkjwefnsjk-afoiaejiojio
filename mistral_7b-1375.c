//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>
#include <sys/types.h>
#include <sys/syscall.h>
#include <asm/unistd.h>

#define LOG_FILE "event.log"

#define __NR_create 220
#define __NR_write 1
#define __NR_close 3
#define __NR_chmod 8
#define __NR_open 5
#define __NR_stat 13
#define __NR_lseek 8
#define __NR_time 15

#define log_open() syscall(__NR_open, LOG_FILE, O_WRONLY | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH)
#define log_close() syscall(__NR_close, fileno(stdout))
#define log_write(str) do { syscall(__NR_write, fileno(stdout), str, strlen(str)); } while(0)
#define log_create() do { mkdir("/var/log", 0755); syscall(__NR_create, LOG_FILE, 0, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH); } while(0)
#define log_chmod(mode) syscall(__NR_chmod, LOG_FILE, mode)

void log_event(char *event) {
  int fd;
  struct stat st;
  char timestamp[20];

  log_open();
  log_create();
  log_chmod(0644);

  get_timestamp(timestamp);
  log_write(timestamp);
  log_write(": ");
  log_write(event);
  log_write("\n");

  fstat(fileno(stdout), &st);
  lseek(fileno(stdout), st.st_size - 1, SEEK_SET);
  write(fileno(stdout), "\033[K", 3); // Clear the last character
  log_close();
}

void get_timestamp(char *timestamp) {
  time_t rawtime;
  struct tm *timeinfo;

  time(&rawtime);
  timeinfo = localtime(&rawtime);

  strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", timeinfo);
}

int main() {
  char event[100] = "System started.";

  log_event(event);

  // Your system initialization code here

  return 0;
}