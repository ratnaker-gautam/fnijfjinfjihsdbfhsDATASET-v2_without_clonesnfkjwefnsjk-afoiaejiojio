//Falcon2-11B DATASET v1.0 Category: Digital Diary ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char* date;
    char* entry;
} diary_entry;

int main() {
    diary_entry diary[] = {
        {"January 1, 2021", "Today I woke up early and went for a run."},
        {"January 2, 2021", "I had a great conversation with a friend today."},
        {"January 3, 2021", "I spent the day working on a project."},
        {"January 4, 2021", "I went to the gym and lifted weights."},
        {"January 5, 2021", "I had a productive day at work."},
        {"January 6, 2021", "I watched a movie with my family."},
        {"January 7, 2021", "I went grocery shopping and cooked dinner."},
        {"January 8, 2021", "I spent the day reading and relaxing."},
        {"January 9, 2021", "I went for a hike and enjoyed the beautiful scenery."},
        {"January 10, 2021", "I cleaned my apartment and did laundry."},
        {"January 11, 2021", "I attended a virtual meeting with my team."},
        {"January 12, 2021", "I finished a book I've been reading."},
        {"January 13, 2021", "I went out to dinner with friends."},
        {"January 14, 2021", "I took a yoga class and felt refreshed."},
        {"January 15, 2021", "I had a productive day at work and completed all my tasks."},
        {"January 16, 2021", "I went for a walk and enjoyed the sunshine."},
        {"January 17, 2021", "I spent the day watching movies and eating popcorn."},
        {"January 18, 2021", "I went to a museum and learned about art history."},
        {"January 19, 2021", "I went to a concert and danced the night away."},
        {"January 20, 2021", "I went to a park and had a picnic with my family."},
        {"January 21, 2021", "I went to a farmer's market and bought fresh produce."},
        {"January 22, 2021", "I spent the day at the beach and swam in the ocean."},
        {"January 23, 2021", "I went to a book club meeting and discussed a new book."},
        {"January 24, 2021", "I went to a movie theater and watched a new release."},
        {"January 25, 2021", "I went to a concert and listened to live music."},
        {"January 26, 2021", "I went to a museum and saw a new exhibit."},
        {"January 27, 2021", "I went to a park and had a picnic with my family."},
        {"January 28, 2021", "I went to a farmer's market and bought fresh produce."},
        {"January 29, 2021", "I spent the day at the beach and swam in the ocean."},
        {"January 30, 2021", "I went to a book club meeting and discussed a new book."},
        {"January 31, 2021", "I went to a movie theater and watched a new release."}
    };

    int num_entries = sizeof(diary) / sizeof(diary_entry);

    printf("Digital Diary\n");
    printf("-------------------------------\n");

    printf("Date\t\tEntry\n");
    printf("-------------------------------\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s\t\t%s\n", diary[i].date, diary[i].entry);
    }

    printf("-------------------------------\n");

    return 0;
}