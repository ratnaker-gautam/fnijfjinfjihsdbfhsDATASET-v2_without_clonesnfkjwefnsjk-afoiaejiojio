//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LEN];
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int num_entries;
} Diary;

Diary* init_diary() {
    Diary* diary = (Diary*) malloc(sizeof(Diary));
    diary->num_entries = 0;
    return diary;
}

void add_entry(Diary* diary, const char* date, const char* entry) {
    if (diary->num_entries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    strncpy(diary->entries[diary->num_entries].date, date, 20);
    strncpy(diary->entries[diary->num_entries].entry, entry, MAX_ENTRY_LEN);

    diary->num_entries++;
}

void print_entries(Diary* diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        printf("%s: %s\n", diary->entries[i].date, diary->entries[i].entry);
    }
}

int main() {
    srand(time(NULL));

    Diary* diary = init_diary();

    char* emotions[] = {"happy", "excited", "sad", "angry", "confused", "bored", "anxious", "content", "frustrated", "grateful"};
    char* activities[] = {"went for a walk", "watched a movie", "met a friend", "cooked a meal", "read a book", "played video games", "worked on a project", "cleaned the house", "took a nap", "went shopping"};

    int num_entries = rand() % 10 + 1;

    for (int i = 0; i < num_entries; i++) {
        char date[20];
        sprintf(date, "%04d-%02d-%02d", rand() % 10000 + 2000, rand() % 13 + 1, rand() % 28 + 1);

        char emotion[20];
        strcpy(emotion, emotions[rand() % 10]);

        char activity[50];
        strcpy(activity, activities[rand() % 10]);

        char entry[MAX_ENTRY_LEN];
        sprintf(entry, "Today I feel %s because I %s.", emotion, activity);

        add_entry(diary, date, entry);
    }

    print_entries(diary);

    return 0;
}