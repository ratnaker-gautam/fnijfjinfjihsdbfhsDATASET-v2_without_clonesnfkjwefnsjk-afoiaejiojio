//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000

struct Entry {
    char date[20];
    char time[20];
    char mood[50];
    char content[500];
};

void addEntry(struct Entry entries[], int size, char* date, char* time, char* mood, char* content) {
    if (size >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    strcpy(entries[size].date, date);
    strcpy(entries[size].time, time);
    strcpy(entries[size].mood, mood);
    strcpy(entries[size].content, content);

    size++;
}

void displayEntries(struct Entry entries[], int size) {
    printf("Digital Diary:\n");
    printf("--------------------\n");

    for (int i = 0; i < size; i++) {
        printf("Date: %s\n", entries[i].date);
        printf("Time: %s\n", entries[i].time);
        printf("Mood: %s\n", entries[i].mood);
        printf("Content:\n%s\n\n", entries[i].content);
    }
}

int main() {
    struct Entry entries[MAX_ENTRIES];
    int size = 0;

    srand(time(NULL));

    addEntry(entries, size, "01/01/2022", "12:00 AM", "Excited", "Today is the first day of my digital diary! I'm so excited to start this new journey.");
    addEntry(entries, size, "01/02/2022", "10:30 PM", "Tired", "It's been a long day, but I'm glad I had this diary to vent to.");

    displayEntries(entries, size);

    return 0;
}