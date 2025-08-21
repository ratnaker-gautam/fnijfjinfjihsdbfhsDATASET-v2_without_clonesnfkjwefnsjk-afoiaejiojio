//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define DIARY_SIZE 500
#define DAY_COUNT 365

typedef struct {
    char date[10];
    char entry[100];
} diary_entry_t;

diary_entry_t diary[DIARY_SIZE];
int curr_day = 0;

void init_diary() {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }
}

void add_entry(char *date, char *entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            strcpy(diary[i].entry, entry);
            return;
        }
    }
    printf("Error: No such date found\n");
}

void display_diary() {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    srand(time(NULL));
    init_diary();

    while (1) {
        char *date = malloc(10 * sizeof(char));
        char *entry = malloc(100 * sizeof(char));
        int day = rand() % DAY_COUNT;

        strcpy(date, day == 0 ? "January 1" : day == 1 ? "January 2" : day == 2 ? "January 3" : "January 4");
        strcpy(entry, day == 0 ? "New year's resolutions" : day == 1 ? "First snow of the year" : day == 2 ? "First coffee of the year" : "First rain of the year");

        add_entry(date, entry);

        free(date);
        free(entry);

        display_diary();
        sleep(1);
    }

    return 0;
}