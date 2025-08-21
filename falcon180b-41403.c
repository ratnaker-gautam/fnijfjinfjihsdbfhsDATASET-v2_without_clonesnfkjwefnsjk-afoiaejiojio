//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
};

int main() {
    FILE *diary_file;
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;
    char input_buffer[MAX_ENTRY_LENGTH];
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    time_t current_time;

    diary_file = fopen("diary.txt", "a+");
    if (diary_file == NULL) {
        fprintf(stderr, "Error opening diary file.\n");
        return 1;
    }

    while (num_entries < MAX_ENTRIES) {
        fprintf(stdout, "Enter a title for your entry:\n");
        fgets(input_buffer, MAX_ENTRY_LENGTH, stdin);
        strcpy(title, input_buffer);
        strtok(title, "\n"); // remove newline character

        fprintf(stdout, "Enter the content of your entry:\n");
        fgets(input_buffer, MAX_ENTRY_LENGTH, stdin);
        strcpy(content, input_buffer);
        strtok(content, "\n"); // remove newline character

        current_time = time(NULL);
        strftime(diary[num_entries].timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&current_time));
        strcpy(diary[num_entries].title, title);
        strcpy(diary[num_entries].content, content);
        num_entries++;
    }

    fprintf(stdout, "Your diary entry has been saved.\n");
    fclose(diary_file);

    return 0;
}