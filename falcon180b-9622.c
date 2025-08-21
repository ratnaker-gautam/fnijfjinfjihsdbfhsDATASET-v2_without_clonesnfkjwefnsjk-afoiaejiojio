//Falcon-180B DATASET v1.0 Category: System event logger ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_EVENTS 1000
#define EVENT_FILE "events.log"

struct event {
    char type[10];
    char message[100];
    time_t timestamp;
};

void log_event(char* type, char* message) {
    struct event event;
    strcpy(event.type, type);
    strcpy(event.message, message);
    time(&event.timestamp);

    FILE* file = fopen(EVENT_FILE, "a");
    if (file == NULL) {
        printf("Error: Could not open event log file.\n");
        return;
    }

    fprintf(file, "%s - %s\n", ctime(&event.timestamp), event.message);
    fclose(file);
}

int main() {
    setbuf(stdout, NULL);
    setbuf(stdin, NULL);

    char input[100];
    while (1) {
        printf("Enter an event (type 'quit' to exit): ");
        fgets(input, 100, stdin);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        log_event(input, "");
    }

    return 0;
}