//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 256
#define KEYWORDS_NUM 5
#define LOGFILE "system.log"

const char *keywords[KEYWORDS_NUM] = {
    "unauthorized",
    "failed login",
    "access denied",
    "brute force",
    "malicious"
};

void check_for_intrusions(const char *line) {
    for (int i = 0; i < KEYWORDS_NUM; i++) {
        regex_t regex;
        if (regcomp(&regex, keywords[i], REG_ICASE) == 0) {
            if (regexec(&regex, line, 0, NULL, 0) == 0) {
                printf("ALERT: Intrusion detected: %s\n", line);
                regfree(&regex);
                return; // Match found, exit
            }
            regfree(&regex);
        } else {
            fprintf(stderr, "Could not compile regex for: %s\n", keywords[i]);
        }
    }
}

void monitor_log_file(const char *logfile) {
    FILE *file = fopen(logfile, "r");
    if (file == NULL) {
        perror("Error opening log file");
        return;
    }

    fseek(file, 0, SEEK_END); // Move to the end of the file

    while (1) {
        char line[MAX_LINE_LENGTH];
        while (fgets(line, sizeof(line), file) != NULL) {
            check_for_intrusions(line);
        }
        fflush(file); // Flush the stream to the file
        sleep(2); // Wait before checking for new entries
        // Reopen the file to check for new lines
        rewind(file);
    }

    fclose(file);
}

int main() {
    printf("Starting Intrusion Detection System...\n");
    monitor_log_file(LOGFILE);
    return 0;
}