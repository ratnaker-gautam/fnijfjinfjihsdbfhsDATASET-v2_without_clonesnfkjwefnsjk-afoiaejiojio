//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 1024

struct diary_entry {
    time_t timestamp;
    char text[MAX_ENTRY_LEN];
};

struct diary {
    struct diary_entry entries[MAX_ENTRIES];
    int num_entries;
};

void add_entry(struct diary *diary, char *text) {
    if (diary->num_entries >= MAX_ENTRIES) {
        fprintf(stderr, "Error: diary is full\n");
        return;
    }

    time(&diary->entries[diary->num_entries].timestamp);
    strcpy(diary->entries[diary->num_entries].text, text);
    diary->num_entries++;
}

void print_entry(struct diary_entry *entry) {
    struct tm *tm = localtime(&entry->timestamp);
    printf("%s\n%s\n\n", asctime(tm), entry->text);
}

void print_diary(struct diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        print_entry(&diary->entries[i]);
    }
}

int main() {
    struct diary diary;
    diary.num_entries = 0;

    char *text = "Dear diary,\n\n"
                  "Today was a good day. I woke up early and went for a run. "
                  "The weather was beautiful, and I felt great. After my run, I "
                  "had breakfast and then went to work. I had a productive day "
                  "at work, and I finished all of my tasks. After work, I went "
                  "to the gym and had a great workout. I came home and made "
                  "dinner, and then I relaxed and watched a movie. I'm feeling "
                  "very grateful for all the good things in my life.\n\n"
                  "Yours truly,\n\n"
                  "Me";

    add_entry(&diary, text);

    text = "Dear diary,\n\n"
                  "Today was a bad day. I woke up late and was late for work. "
                  "I had a bad day at work, and I didn't finish all of my tasks. "
                  "After work, I went to the gym and had a bad workout. I came "
                  "home and made dinner, and then I relaxed and watched a movie. "
                  "I'm feeling very down and discouraged.\n\n"
                  "Yours truly,\n\n"
                  "Me";

    add_entry(&diary, text);

    print_diary(&diary);

    return 0;
}