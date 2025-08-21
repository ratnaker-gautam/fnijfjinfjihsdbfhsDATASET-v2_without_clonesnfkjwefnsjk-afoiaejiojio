//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: retro
#include <stdio.h>
#include <string.h>
#include <time.h>

#define DAY_COUNT 30
#define MONTH_COUNT 12

typedef struct {
    char day[3];
    char month[3];
    char year[4];
    char entry[50];
} diary_entry_t;

diary_entry_t diary[MONTH_COUNT][DAY_COUNT];
int current_day = 1;
int current_month = 1;

void init_diary() {
    int i, j;

    for (i = 0; i < MONTH_COUNT; i++) {
        for (j = 0; j < DAY_COUNT; j++) {
            diary[i][j].day[0] = '0' + (i * 30 + j) % 10;
            diary[i][j].day[1] = '0' + (i * 30 + j) / 10;
            diary[i][j].month[0] = '0' + (i + 1) % 10;
            diary[i][j].month[1] = '0' + (i + 1) / 10;
            diary[i][j].year[0] = '2' + (i + 1) / 100;
            diary[i][j].year[1] = '0' + (i + 1) % 100;
            diary[i][j].entry[0] = '\0';
        }
    }
}

void add_entry(const char *day, const char *month, const char *year, const char *entry) {
    int i, j;

    for (i = 0; i < MONTH_COUNT; i++) {
        for (j = 0; j < DAY_COUNT; j++) {
            if (strcmp(diary[i][j].day, day) == 0 &&
                strcmp(diary[i][j].month, month) == 0 &&
                strcmp(diary[i][j].year, year) == 0) {
                strcpy(diary[i][j].entry, entry);
                return;
            }
        }
    }
    printf("Error: No such entry found\n");
}

void display_diary() {
    int i, j;

    for (i = 0; i < MONTH_COUNT; i++) {
        for (j = 0; j < DAY_COUNT; j++) {
            printf("%c%c%c %c%c%c %c%c%c %s\n",
                   diary[i][j].day[0], diary[i][j].day[1], diary[i][j].month[0],
                   diary[i][j].month[1], diary[i][j].year[0], diary[i][j].year[1],
                   diary[i][j].entry);
        }
    }
}

int main() {
    init_diary();

    // Add some entries
    add_entry("10", "February", "2022", "Went to the park");
    add_entry("15", "March", "2022", "Visited grandma");
    add_entry("20", "April", "2022", "Went on a hike");

    // Display the diary
    display_diary();

    return 0;
}