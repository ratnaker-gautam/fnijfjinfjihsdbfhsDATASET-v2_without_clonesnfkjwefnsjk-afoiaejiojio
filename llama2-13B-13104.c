//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: funny
#include <stdio.h>
#include <string.h>
#include <time.h>

// Define some funny log levels
#define FATAL_ERROR   "WATCH OUT! 🚨 Your program is on FIRE! 🔥"
#define SEVERE_WARNING "OH NO! 😱 Your code is BROKEN! 💔"
#define WARNING "HMMM... 🤔 Your program might be BUGGY! 🐞"
#define NOTICE "HEY! 👋 Your code is doing something RIGHT! 👍"
#define INFORMATIONAL "YOLO! 🤪 Your program is just DOING THINGS! 💪"

// Define some funny log message formats
#define FMT_FATAL(message) \
    FATAL_ERROR ": %s\n", message
#define FMT_SEVERE(message) \
    SEVERE_WARNING ": %s\n", message
#define FMT_WARNING(message) \
    WARNING ": %s\n", message
#define FMT_NOTICE(message) \
    NOTICE ": %s\n", message
#define FMT_INFORMATIONAL(message) \
    INFORMATIONAL ": %s\n", message

// Define some funny log functions
void fatal_error(const char *message) {
    printf(FMT_FATAL(message), message);
    exit(1);
}

void severe_warning(const char *message) {
    printf(FMT_SEVERE(message), message);
}

void warning(const char *message) {
    printf(FMT_WARNING(message), message);
}

void notice(const char *message) {
    printf(FMT_NOTICE(message), message);
}

void informational(const char *message) {
    printf(FMT_INFORMATIONAL(message), message);
}

int main() {
    // Log some funny messages
    fatal_error("OH NO! The sky is FALLING!");
    severe_warning("Your code is BROKEN! 😱");
    warning("HMMM... Your program might be BUGGY! 🐞");
    notice("HEY! Your code is doing something RIGHT! 👍");
    informational("YOLO! Your program is just DOING THINGS! 💪");

    return 0;
}