//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <syslog.h>
#include <string.h>
#include <errno.h>

#define LOG_FACILITY LOG_LOCAL0
#define LOG_LEVEL LOG_NOTICE

// Custom log output function
void log_event(int level, const char *format, ...)
{
  va_list args;
  char buf[1024];

  // Open the system log
  openlog("RomeoAndJuliet", LOG_PID, LOG_FACILITY);

  // Format the log message
  va_start(args, format);
  vsnprintf(buf, sizeof(buf), format, args);
  va_end(args);

  // Write the log message to the system log
  syslog(level, "%s", buf);

  // Close the system log
  closelog();
}

// Romeo and Juliet's tragic love story
void romeo_and_juliet()
{
  // Set the log level
  setlogmask(LOG_MASK(LOG_LEVEL));

  // Log the beginning of the story
  log_event(LOG_LEVEL, "Romeo meets Juliet at a ball.");

  // Log their forbidden love
  log_event(LOG_LEVEL, "Romeo and Juliet fall in love, despite their families' feud.");

  // Log their secret marriage
  log_event(LOG_LEVEL, "Romeo and Juliet get married in secret.");

  // Log the discovery of their marriage
  log_event(LOG_LEVEL, "Their marriage is discovered, and Romeo is banished from Verona.");

  // Log Juliet's despair
  log_event(LOG_LEVEL, "Juliet is heartbroken, and takes a potion to appear dead.");

  // Log Romeo's return
  log_event(LOG_LEVEL, "Romeo returns to Verona, but finds Juliet seemingly dead.");

  // Log Romeo's suicide
  log_event(LOG_LEVEL, "Romeo, thinking Juliet is dead, takes his own life.");

  // Log Juliet's awakening
  log_event(LOG_LEVEL, "Juliet awakens to find Romeo dead, and takes her own life.");

  // Log the end of the tragedy
  log_event(LOG_LEVEL, "Romeo and Juliet's tragic love story ends in death.");
}

int main()
{
  // Tell the tragic love story of Romeo and Juliet
  romeo_and_juliet();

  return 0;
}