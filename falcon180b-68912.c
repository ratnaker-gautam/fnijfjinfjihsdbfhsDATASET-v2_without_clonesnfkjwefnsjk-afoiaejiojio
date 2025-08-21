//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_LEN 80

typedef struct {
    char text[MAX_LEN];
    char keyword[MAX_LEN];
} Fortune;

void init_fortunes(Fortune fortunes[]) {
    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';
        fortunes[i].keyword[0] = '\0';
    }
}

void read_fortunes(FILE *fp, Fortune fortunes[]) {
    char line[MAX_LEN];
    int i = 0;
    while (fgets(line, MAX_LEN, fp)!= NULL && i < MAX_FORTUNES) {
        sscanf(line, "%s %s", fortunes[i].text, fortunes[i].keyword);
        i++;
    }
}

int main() {
    srand(time(NULL));
    Fortune fortunes[MAX_FORTUNES];
    init_fortunes(fortunes);
    FILE *fp = fopen("fortunes.txt", "r");
    if (fp == NULL) {
        printf("Error opening fortunes file.\n");
        return 1;
    }
    read_fortunes(fp, fortunes);
    fclose(fp);

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose an option:\n");
        printf("1. Get a random fortune\n");
        printf("2. Search for a specific fortune\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int index = rand() % MAX_FORTUNES;
                printf("%s\n", fortunes[index].text);
                break;
            case 2:
                char keyword[MAX_LEN];
                printf("Enter a keyword: ");
                scanf("%s", keyword);
                int found = 0;
                int i;
                for (i = 0; i < MAX_FORTUNES; i++) {
                    if (fortunes[i].keyword[0]!= '\0' && strcmp(fortunes[i].keyword, keyword) == 0) {
                        printf("%s\n", fortunes[i].text);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("No fortunes found with that keyword.\n");
                }
                break;
            case 3:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}