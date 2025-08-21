//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: imaginative
// The Enchanting Tale of the Logging Leprechaun

#include <stdio.h>
#include <syslog.h>

// The Leprechaun's Treasure Chest of Log Levels
#define LOG_DEBUG  1
#define LOG_INFO   2
#define LOG_WARN   3
#define LOG_ERROR  4
#define LOG_CRIT   5
#define LOG_ALERT  6
#define LOG_EMERG  7

// The Leprechaun's Magical Log Handler
void log_message(int level, char *message) {
  // Open the magical portal to the log file
  openlog("Leprechaun's Logbook", LOG_CONS | LOG_PID, LOG_USER);

  // Summon the log level's enchantments
  switch (level) {
    case LOG_DEBUG:  syslog(LOG_DEBUG, "%s", message); break;
    case LOG_INFO:   syslog(LOG_INFO, "%s", message); break;
    case LOG_WARN:   syslog(LOG_WARN, "%s", message); break;
    case LOG_ERROR:  syslog(LOG_ERROR, "%s", message); break;
    case LOG_CRIT:   syslog(LOG_CRIT, "%s", message); break;
    case LOG_ALERT:  syslog(LOG_ALERT, "%s", message); break;
    case LOG_EMERG:  syslog(LOG_EMERG, "%s", message); break;
    default:         syslog(LOG_INFO, "%s", message); break;
  }

  // Close the portal, sealing the log's secrets within
  closelog();
}

// The Leprechaun's Pot of Gold
int main() {
  // Record the Leprechaun's steps
  log_message(LOG_DEBUG, "Leprechaun dances through the meadow.");
  log_message(LOG_INFO, "Leprechaun finds a sparkling golden coin.");
  log_message(LOG_WARN, "Giant approaches the Leprechaun.");
  log_message(LOG_ERROR, "Leprechaun narrowly escapes the giant's grasp.");

  // Alas, the Leprechaun's luck runs out...
  log_message(LOG_CRIT, "Giant grabs the Leprechaun's treasure chest.");
  log_message(LOG_ALERT, "Leprechaun's treasure lost forever.");
  log_message(LOG_EMERG, "Leprechaun's heart sinks.");

  // The End of the Leprechaun's Tale
  return 0;
}