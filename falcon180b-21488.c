//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000

struct entry {
    time_t timestamp;
    char text[1000];
};

int main() {
    FILE *file;
    char filename[50];
    int i, j;
    time_t now;
    struct entry entries[MAX_ENTRIES];

    printf("Welcome to the Digital Diary!\n");

    for(i=0; i<MAX_ENTRIES; i++) {
        entries[i].timestamp = 0;
        entries[i].text[0] = '\0';
    }

    srand(time(NULL));
    j = rand() % MAX_ENTRIES;
    entries[j].timestamp = time(NULL);
    sprintf(entries[j].text, "Dear Diary, today is a beautiful day. The sun is shining and the birds are singing. I feel at peace with the world.\n");

    printf("Your first entry:\n%s", entries[j].text);

    while(1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Write a new entry\n");
        printf("2. Read previous entries\n");
        printf("3. Save diary\n");
        printf("4. Quit\n");

        scanf("%d", &i);

        switch(i) {
            case 1:
                printf("Enter your thoughts:\n");
                fgets(entries[j].text, 1000, stdin);
                entries[j].timestamp = time(NULL);
                printf("Entry saved.\n");
                break;

            case 2:
                printf("Previous entries:\n");
                for(i=0; i<MAX_ENTRIES; i++) {
                    if(entries[i].timestamp!= 0) {
                        printf("%ld: %s", entries[i].timestamp, entries[i].text);
                    }
                }
                break;

            case 3:
                printf("Saving diary...\n");
                sprintf(filename, "diary_%ld.txt", time(NULL));
                file = fopen(filename, "w");

                if(file!= NULL) {
                    for(i=0; i<MAX_ENTRIES; i++) {
                        if(entries[i].timestamp!= 0) {
                            fprintf(file, "%ld: %s\n", entries[i].timestamp, entries[i].text);
                        }
                    }

                    fclose(file);
                    printf("Diary saved successfully!\n");
                } else {
                    printf("Error saving diary.\n");
                }
                break;

            case 4:
                printf("Goodbye!\n");
                exit(0);

            default:
                printf("Invalid option.\n");
        }
    }

    return 0;
}