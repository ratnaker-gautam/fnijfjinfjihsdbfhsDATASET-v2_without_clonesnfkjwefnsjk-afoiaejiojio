//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 10
#define ENTRY_SIZE 256

struct DiaryEntry {
    time_t timestamp;
    char text[ENTRY_SIZE];
};

void print_entry(struct DiaryEntry entry) {
    char* time_str = ctime(&entry.timestamp);
    printf("%s", time_str);
    printf(" - %s\n", entry.text);
}

void add_entry(struct DiaryEntry diary[], char text[]) {
    time_t now = time(NULL);
    struct DiaryEntry new_entry = {now, text};

    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (diary[i].timestamp == 0) {
            diary[i] = new_entry;
            break;
        }
    }
}

int main() {
    struct DiaryEntry diary[MAX_ENTRIES] = {0};
    char input[ENTRY_SIZE];

    while (1) {
        printf("Really?! You're writing in your diary again?!\n");
        printf("What's new this time?\n");
        fgets(input, ENTRY_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0'; // remove newline character

        if (strlen(input) > 0) {
            add_entry(diary, input);
            printf("Wow, you wrote an entry! I'm impressed!\n");
        } else {
            printf("You didn't write anything? Oh well, maybe next time.\n");
        }

        printf("\n");
        system("clear"); // or use your preferred way to clear the terminal
    }

    return 0;
}