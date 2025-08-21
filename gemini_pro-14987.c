//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <errno.h>

// Paranoia level: MAXIMUM

#define PARANOIA_LEVEL 10

#if PARANOIA_LEVEL < 10
#error "Paranoia level must be at least 10"
#endif

// Constants
#define MAX_TEMPERATURE 100.0
#define MIN_TEMPERATURE 0.0
#define TEMPERATURE_WARNING_THRESHOLD 90.0
#define TEMPERATURE_CRITICAL_THRESHOLD 95.0
#define TEMPERATURE_FILE "/sys/class/thermal/thermal_zone0/temp"
#define LOG_FILE "/var/log/temperature-monitor.log"
#define MAX_LOG_ENTRIES 1000
#define LOG_ENTRY_SIZE 100

// Function prototypes
int read_temperature();
void log_temperature(double temperature);
void check_temperature(double temperature);
void send_alert(double temperature);
void daemonize();

// Main function
int main() {
  // Daemonize to run in the background
  daemonize();

  // Main loop
  while (1) {
    // Read the temperature
    double temperature = read_temperature();

    // Log the temperature
    log_temperature(temperature);

    // Check the temperature
    check_temperature(temperature);

    // Sleep for 1 minute
    sleep(60);
  }

  return 0;
}

// Function to read the temperature from the temperature file
int read_temperature() {
  // Open the temperature file
  int fd = open(TEMPERATURE_FILE, O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(1);
  }

  // Read the temperature from the file
  char buffer[10];
  if (read(fd, buffer, 10) == -1) {
    perror("read");
    exit(1);
  }

  // Close the temperature file
  close(fd);

  // Convert the temperature to a double
  return atof(buffer) / 1000.0;
}

// Function to log the temperature
void log_temperature(double temperature) {
  // Open the log file
  FILE *fp = fopen(LOG_FILE, "a");
  if (fp == NULL) {
    perror("fopen");
    exit(1);
  }

  // Write the log entry
  fprintf(fp, "%.2f\n", temperature);

  // Close the log file
  fclose(fp);
}

// Function to check the temperature
void check_temperature(double temperature) {
  // Check if the temperature is above the warning threshold
  if (temperature > TEMPERATURE_WARNING_THRESHOLD) {
    // Send an alert
    send_alert(temperature);
  }

  // Check if the temperature is above the critical threshold
  if (temperature > TEMPERATURE_CRITICAL_THRESHOLD) {
    // Shut down the system
    system("shutdown -h now");
  }
}

// Function to send an alert
void send_alert(double temperature) {
  // Send an email alert
  char command[100];
  snprintf(command, 100, "echo \"The temperature is %.2f degrees Celsius!\" | mail -s \"Temperature Alert\" myemail@example.com", temperature);
  system(command);
}

// Function to daemonize the process
void daemonize() {
  // Fork the process
  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    exit(1);
  }

  // If this is the parent process, exit
  if (pid > 0) {
    exit(0);
  }

  // If this is the child process, continue
  setsid();

  // Fork again to prevent the process from being a session leader
  pid = fork();
  if (pid == -1) {
    perror("fork");
    exit(1);
  }

  // If this is the parent process, exit
  if (pid > 0) {
    exit(0);
  }

  // If this is the child process, continue
  umask(0);

  // Close all open file descriptors
  for (int i = 0; i < sysconf(_SC_OPEN_MAX); i++) {
    close(i);
  }

  // Redirect stdin, stdout, and stderr to /dev/null
  int fd = open("/dev/null", O_RDWR);
  dup2(fd, STDIN_FILENO);
  dup2(fd, STDOUT_FILENO);
  dup2(fd, STDERR_FILENO);
  close(fd);
}