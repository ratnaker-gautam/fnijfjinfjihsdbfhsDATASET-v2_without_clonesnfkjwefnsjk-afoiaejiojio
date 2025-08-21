//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINES 100000
#define MAX_LINE_LEN 1024

typedef struct {
    char *line;
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LINES];
int num_entries = 0;

void add_entry(char *line) {
    if (num_entries >= MAX_LINES) {
        printf("Log is full!\n");
        return;
    }
    log[num_entries].line = strdup(line);
    log[num_entries].timestamp = time(NULL);
    num_entries++;
}

void print_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }
    printf("Log entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", log[i].line, ctime(&log[i].timestamp));
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LEN];
    char filename[MAX_LINE_LEN];

    printf("Enter log file name: ");
    scanf("%s", filename);

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        add_entry(line);
    }

    fclose(file);

    printf("Number of entries: %d\n", num_entries);
    print_entries();

    return 0;
}