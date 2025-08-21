//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LENGTH 256
#define MAX_LOG_ENTRIES 100

typedef struct {
    char entry[MAX_LOG_LENGTH];
} LogEntry;

typedef struct {
    LogEntry logs[MAX_LOG_ENTRIES];
    int count;
} LoveDiary;

// Function to add a log entry to the love diary
void addLogEntry(LoveDiary *diary, const char *entry) {
    if (diary->count < MAX_LOG_ENTRIES) {
        strncpy(diary->logs[diary->count++].entry, entry, MAX_LOG_LENGTH);
    } else {
        printf("Oh, my heart is too full! Cannot add more memories.\n");
    }
}

// Function to analyze the love logs and count love-related keywords
void analyzeLogs(LoveDiary *diary) {
    int loveCount = 0, kissCount = 0, heartCount = 0;
    
    for (int i = 0; i < diary->count; i++) {
        const char *entry = diary->logs[i].entry;

        // Counting occurrences of romantic words
        if (strstr(entry, "love")) loveCount++;
        if (strstr(entry, "kiss")) kissCount++;
        if (strstr(entry, "heart")) heartCount++;
    }

    printf("\nBeloved Diary Analysis:\n");
    printf("Number of times 'love' was mentioned: %d\n", loveCount);
    printf("Number of sweet 'kisses' shared: %d\n", kissCount);
    printf("Number of 'hearts' felt: %d\n", heartCount);
}

// Function to display the love diary entries
void displayDiary(LoveDiary *diary) {
    printf("\nDear Diary, the love log entries are:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("%d: %s\n", i + 1, diary->logs[i].entry);
    }
}

int main() {
    LoveDiary myDiary;
    myDiary.count = 0;

    // Adding entries to our love diary
    addLogEntry(&myDiary, "Today, we whispered our love under the stars.");
    addLogEntry(&myDiary, "A sweet kiss under the blooming cherry blossoms stole my heart.");
    addLogEntry(&myDiary, "Our hearts danced together like the waves on a calm sea.");
    addLogEntry(&myDiary, "I wrote you love letters, cherished moments eternal.");
    addLogEntry(&myDiary, "A gentle kiss to each others' foreheads, a promise unspoken.");
    addLogEntry(&myDiary, "Every heartbeat echoing our love, a melody divine.");
    addLogEntry(&myDiary, "I cannot wait to fill with you the pages of forever.");
    addLogEntry(&myDiary, "In your embrace, my heart found its home.");

    // Displaying the love diary
    displayDiary(&myDiary);
    
    // Analyzing the love logs
    analyzeLogs(&myDiary);

    return 0;
}