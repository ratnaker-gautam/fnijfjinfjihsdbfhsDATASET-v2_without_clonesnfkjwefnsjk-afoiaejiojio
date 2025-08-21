//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_TIME_TRAVELS 10
#define MAX_LINE_LENGTH 100

typedef struct {
    char filename[MAX_LINE_LENGTH];
    int timestamp;
} FileEntry;

typedef struct {
    FileEntry files[MAX_TIME_TRAVELS];
    int current_index;
} TimeMachine;

void travel_back_in_time(TimeMachine* tm) {
    if (tm->current_index > 0) {
        tm->current_index--;
    }
}

void travel_forward_in_time(TimeMachine* tm) {
    if (tm->current_index < MAX_TIME_TRAVELS - 1) {
        tm->current_index++;
    }
}

void save_file(TimeMachine* tm, char* filename) {
    FILE* file = fopen(filename, "w");
    if (file != NULL) {
        fwrite(&(tm->files[tm->current_index].filename), sizeof(char), strlen(tm->files[tm->current_index].filename), file);
        fwrite(&(tm->files[tm->current_index].timestamp), sizeof(int), 1, file);
        fclose(file);
    }
}

void load_file(TimeMachine* tm, char* filename) {
    FILE* file = fopen(filename, "r");
    if (file != NULL) {
        fread(&(tm->files[tm->current_index].filename), sizeof(char), strlen(tm->files[tm->current_index].filename), file);
        fread(&(tm->files[tm->current_index].timestamp), sizeof(int), 1, file);
        fclose(file);
    }
}

void initialize_time_machine(TimeMachine* tm) {
    tm->current_index = 0;
    for (int i = 0; i < MAX_TIME_TRAVELS; i++) {
        strcpy(tm->files[i].filename, "");
        tm->files[i].timestamp = 0;
    }
}

int main(int argc, char** argv) {
    TimeMachine tm;
    initialize_time_machine(&tm);

    while (1) {
        printf("Current location: %s, Timestamp: %d\n", tm.files[tm.current_index].filename, tm.files[tm.current_index].timestamp);
        printf("Enter command (t for travel, s for save, q for quit): ");
        char command;
        scanf("%c", &command);

        if (command == 't') {
            char destination[MAX_LINE_LENGTH];
            printf("Enter destination: ");
            scanf("%s", destination);
            if (strcmp(destination, "home") == 0) {
                travel_back_in_time(&tm);
            } else {
                travel_forward_in_time(&tm);
                load_file(&tm, destination);
            }
        } else if (command == 's') {
            char filename[MAX_LINE_LENGTH];
            printf("Enter filename: ");
            scanf("%s", filename);
            save_file(&tm, filename);
        } else if (command == 'q') {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}