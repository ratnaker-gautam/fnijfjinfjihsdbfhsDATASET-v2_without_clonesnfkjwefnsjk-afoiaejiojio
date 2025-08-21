//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* diary, int num_entries, char* text) {
    if(num_entries >= MAX_ENTRIES) {
        printf("Thou hast reached the limit of entries in thy diary.\n");
        return;
    }

    diary[num_entries].timestamp = time(NULL);
    strncpy(diary[num_entries].text, text, MAX_ENTRY_LENGTH);
    printf("Entry added:\n%s\n", diary[num_entries].text);
}

void view_diary(struct entry* diary, int num_entries) {
    if(num_entries == 0) {
        printf("Thy diary is empty.\n");
        return;
    }

    printf("Diary entries:\n");
    for(int i = 0; i < num_entries; i++) {
        char date_str[30];
        strftime(date_str, 30, "%d/%m/%Y", localtime(&diary[i].timestamp));
        printf("%s - %s\n", date_str, diary[i].text);
    }
}

int main() {
    srand(time(NULL));

    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    char* verbs[] = {"dost", "hast", "art", "wilt", "canst", "shalt", "shouldst", "wouldst", "might", "must"};
    char* nouns[] = {"kingdom", "castle", "knight", "dragon", "sword", "shield", "horse", "armor", "jester", "maiden"};
    char* adjectives[] = {"brave", "fair", "noble", "wise", "fierce", "loyal", "valiant", "gallant", "daring", "chivalrous"};

    while(1) {
        printf("What dost thou wish to do?\n");
        printf("1. Add an entry to thy diary\n");
        printf("2. View thy diary\n");
        printf("3. Exit\n");

        int choice = rand() % 3;
        switch(choice) {
            case 0:
                add_entry(diary, num_entries, "Today I vanquished a fierce dragon with my trusty sword.");
                break;
            case 1:
                printf("Enter thy thoughts:\n");
                char text[MAX_ENTRY_LENGTH];
                fgets(text, MAX_ENTRY_LENGTH, stdin);
                add_entry(diary, num_entries, text);
                break;
            case 2:
                view_diary(diary, num_entries);
                break;
            case 3:
                printf("Farewell, dear diary.\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }

        num_entries++;
    }

    return 0;
}