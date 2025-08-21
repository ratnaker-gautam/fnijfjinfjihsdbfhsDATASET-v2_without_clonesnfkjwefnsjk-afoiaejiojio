//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_DELAY_TIME 500000

int main() {
    char input_buffer[MAX_LINE_LENGTH];
    char *token;
    int line_number = 0;
    int delay_time = 0;
    int total_errors = 0;
    int current_errors = 0;
    time_t start_time, end_time;

    printf("Post-Apocalyptic QoS Monitor - Initializing...\n");
    printf("Scanning for network activity...\n");

    while (fgets(input_buffer, MAX_LINE_LENGTH, stdin)!= NULL) {
        line_number++;
        token = strtok(input_buffer, " ");
        while (token!= NULL) {
            if (strcasecmp(token, "ERROR") == 0) {
                current_errors++;
            } else if (strcasecmp(token, "DELAY") == 0) {
                token = strtok(NULL, " ");
                if (token!= NULL) {
                    delay_time = atoi(token);
                    if (delay_time > MAX_DELAY_TIME) {
                        printf("Line %d: Delay time of %d ms exceeds maximum threshold of %d ms.\n", line_number, delay_time, MAX_DELAY_TIME);
                        total_errors++;
                    }
                }
            }
            token = strtok(NULL, " ");
        }
    }

    end_time = time(NULL);
    printf("Scan complete.\n");
    printf("Total lines scanned: %d\n", line_number);
    printf("Total errors detected: %d\n", total_errors);
    printf("Average errors per line: %.2f\n", (float)total_errors / line_number);
    printf("Scan duration: %ld seconds\n", end_time - start_time);

    return 0;
}