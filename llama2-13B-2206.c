//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DAY_COUNT 31
#define MAX_ENTRY_LENGTH 256

typedef struct {
    char date[10];
    char entry[MAX_ENTRY_LENGTH];
} diary_entry_t;

diary_entry_t diary[DAY_COUNT];
int current_day = 0;

void init_diary() {
    int i;
    for (i = 0; i < DAY_COUNT; i++) {
        strcpy(diary[i].date, " ");
        diary[i].entry[0] = '\0';
    }
}

void add_entry(const char *date, const char *entry) {
    int day_index = current_day % DAY_COUNT;
    strcpy(diary[day_index].date, date);
    strcpy(diary[day_index].entry, entry);
    current_day++;
}

void display_diary() {
    int i;
    for (i = 0; i < DAY_COUNT; i++) {
        printf("%s\n%s", diary[i].date, diary[i].entry);
    }
}

int main() {
    init_diary();

    char prompt[] = "--- Digital Diary ---\n";
    char date_str[10];
    char entry_str[MAX_ENTRY_LENGTH];

    while (1) {
        printf("%s%s%s", prompt, date_str, entry_str);
        fgets(date_str, 10, stdin);
        fgets(entry_str, MAX_ENTRY_LENGTH, stdin);

        add_entry(date_str, entry_str);

        display_diary();

        printf("\nDo you want to add another entry? (y/n): ");
        char answer;
        scanf(" %c", &answer);

        if (answer == 'n') {
            break;
        }
    }

    return 0;
}