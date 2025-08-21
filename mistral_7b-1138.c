//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#define MAX_ENTRY 100
#define ENTRY_LEN 256
#define SIZEOF_DATE 25

typedef struct {
    time_t timestamp;
    char title[ENTRY_LEN];
    char content[ENTRY_LEN];
} DiaryEntry;

void validate_input(char str[], int max_len) {
    int len = strlen(str);
    if (len > max_len - 1) {
        printf("Error: String too long.\n");
        exit(EXIT_FAILURE);
    }
}

time_t get_current_timestamp() {
    time_t rawtime;
    struct tm *timeinfo;
    char time_string[SIZEOF_DATE];

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    strftime(time_string, SIZEOF_DATE, "%Y-%m-%d %H:%M:%S", timeinfo);

    return mktime(timeinfo);
}

int main() {
    DiaryEntry entries[MAX_ENTRY];
    int current_entry = 0;

    while (1) {
        printf("\nUltra Precise Digital Diary v1.0.0\n");
        printf("----------------------------------\n");

        time_t current_time = get_current_timestamp();
        struct tm *time_info = localtime(&current_time);

        printf("Current Time: %s\n", asctime(time_info));

        printf("\nEnter Title (max %d characters): ", ENTRY_LEN - 1);
        char title[ENTRY_LEN];
        fgets(title, ENTRY_LEN, stdin);
        title[strcspn(title, "\n")] = '\0';
        validate_input(title, ENTRY_LEN);

        printf("\nEnter Content (max %d characters): ", ENTRY_LEN - 1);
        char content[ENTRY_LEN];
        fgets(content, ENTRY_LEN, stdin);
        content[strcspn(content, "\n")] = '\0';
        validate_input(content, ENTRY_LEN);

        entries[current_entry].timestamp = current_time;
        strcpy(entries[current_entry].title, title);
        strcpy(entries[current_entry].content, content);

        current_entry++;

        if (current_entry >= MAX_ENTRY) {
            printf("\nError: Maximum number of entries reached.\n");
            break;
        }

        printf("\nEntry saved successfully.\n");
    }

    return EXIT_SUCCESS;
}