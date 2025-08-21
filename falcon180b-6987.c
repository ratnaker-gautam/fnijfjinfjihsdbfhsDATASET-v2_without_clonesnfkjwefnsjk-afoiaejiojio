//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

typedef struct {
    time_t timestamp;
    char entry[256];
} DiaryEntry;

void init(DiaryEntry* entries) {
    for(int i=0; i<MAX_ENTRIES; i++) {
        entries[i].timestamp = 0;
        entries[i].entry[0] = '\0';
    }
}

time_t getTimestamp() {
    time_t result = 0;
    time(&result);
    return result;
}

int addEntry(DiaryEntry* entries) {
    int i = 0;
    while(i<MAX_ENTRIES && entries[i].timestamp!= 0) {
        i++;
    }
    if(i==MAX_ENTRIES) {
        return -1;
    }
    entries[i].timestamp = getTimestamp();
    printf("Enter your diary entry: ");
    scanf("%s", entries[i].entry);
    return 0;
}

int viewEntry(DiaryEntry* entries, int index) {
    if(index<0 || index>=MAX_ENTRIES) {
        return -1;
    }
    printf("Timestamp: %s\n", ctime(&entries[index].timestamp));
    printf("Entry: %s\n", entries[index].entry);
    return 0;
}

int main() {
    DiaryEntry entries[MAX_ENTRIES];
    init(entries);

    int choice;
    while(1) {
        printf("1. Add Entry\n2. View Entry\n3. Exit\n");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                addEntry(entries);
                break;
            case 2:
                printf("Enter entry index: ");
                scanf("%d", &choice);
                viewEntry(entries, choice-1);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}