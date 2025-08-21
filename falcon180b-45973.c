//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNE_LENGTH 80
#define MAX_FORTUNES 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int num_fortunes;

void generate_fortunes() {
    FILE *file;
    char line[MAX_FORTUNE_LENGTH];
    int i = 0;

    file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_FORTUNE_LENGTH, file)!= NULL) {
        if (i >= MAX_FORTUNES) {
            printf("Warning: Reached maximum number of fortunes (%d).\n", MAX_FORTUNES);
            break;
        }
        fortunes[i].length = strlen(line);
        strcpy(fortunes[i].text, line);
        i++;
    }

    fclose(file);
    num_fortunes = i;
}

void tell_fortune() {
    int fortune_index;
    time_t now;

    time(&now);
    srand(now);
    fortune_index = rand() % num_fortunes;

    printf("Your fortune:\n%s\n", fortunes[fortune_index].text);
}

int main() {
    generate_fortunes();
    tell_fortune();

    return 0;
}