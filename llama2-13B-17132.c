//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the diary structure
typedef struct {
    int day; // current day of the month
    int month; // current month
    int year; // current year
    int entry_count; // number of entries made today
    int total_entries; // total number of entries
    double avg_score; // average score of all entries
} diary_t;

// Function to initialize the diary
void init_diary(diary_t *d) {
    d->day = 1; // today is the first day of the month
    d->month = 1; // today is the first month of the year
    d->year = 2023; // current year is 2023
    d->entry_count = 0; // no entries have been made yet
    d->total_entries = 0; // total number of entries is 0
    d->avg_score = 0.0; // average score is 0.0
}

// Function to make an entry in the diary
void make_entry(diary_t *d, double score) {
    d->entry_count++; // increase the number of entries made today
    d->total_entries++; // increase the total number of entries
    d->avg_score += score; // add the score to the average score
    d->avg_score /= d->entry_count; // update the average score
    printf("Today's score: %f\n", score);
}

// Function to display the diary
void display_diary(diary_t *d) {
    printf("Diary for %d-%d-%d\n", d->month, d->day, d->year);
    printf("Total entries: %d\n", d->total_entries);
    printf("Average score: %f\n", d->avg_score);
    printf("Entries made today: %d\n", d->entry_count);
}

int main() {
    diary_t d; // initialize the diary
    init_diary(&d);

    // Make some entries
    make_entry(&d, 85.0);
    make_entry(&d, 90.0);
    make_entry(&d, 80.0);

    // Display the diary
    display_diary(&d);

    return 0;
}