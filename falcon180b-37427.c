//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_ALIENS 1000
#define MAX_YEARS 100

typedef struct {
    int year;
    int num_aliens;
} InvasionRecord;

void generate_invasion_record(InvasionRecord *record, int year) {
    srand(time(NULL));
    record->year = year;
    record->num_aliens = rand() % MAX_ALIENS;
}

void print_invasion_record(InvasionRecord record) {
    printf("In the year %d, %d aliens invaded.\n", record.year, record.num_aliens);
}

int main() {
    InvasionRecord invasion_records[MAX_YEARS];
    int total_aliens = 0;
    int num_invasions = 0;
    int max_aliens_in_year = 0;
    int max_aliens_year = 0;

    for (int i = 0; i < MAX_YEARS; ++i) {
        generate_invasion_record(&invasion_records[i], i + 1);
        total_aliens += invasion_records[i].num_aliens;
        ++num_invasions;

        if (invasion_records[i].num_aliens > max_aliens_in_year) {
            max_aliens_in_year = invasion_records[i].num_aliens;
            max_aliens_year = i + 1;
        }
    }

    double avg_aliens_per_year = (double)total_aliens / num_invasions;
    double prob_of_invasion = (double)num_invasions / MAX_YEARS;

    printf("Over the course of %d years, there were a total of %d alien invasions.\n",
           MAX_YEARS, num_invasions);
    printf("The average number of aliens per invasion was %.2f.\n", avg_aliens_per_year);
    printf("The probability of an alien invasion in any given year was %.2f.\n", prob_of_invasion);
    printf("The year with the most aliens was %d, with %d aliens.\n", max_aliens_year, max_aliens_in_year);

    return 0;
}