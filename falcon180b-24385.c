//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

struct {
    char text[MAX_FORTUNE_LENGTH];
    int is_active;
} fortunes[MAX_FORTUNES];

int num_fortunes = 0;

void init_fortunes() {
    FILE *f;
    char line[MAX_FORTUNE_LENGTH];
    int i = 0;

    f = fopen("fortunes.txt", "r");
    if (!f) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_FORTUNE_LENGTH, f)) {
        if (i >= MAX_FORTUNES) {
            printf("Warning: too many fortunes in file.\n");
            break;
        }

        strcpy(fortunes[i].text, line);
        fortunes[i].is_active = 1;
        i++;
    }

    num_fortunes = i;
    fclose(f);
}

void deactivate_fortune(int index) {
    fortunes[index].is_active = 0;
}

void activate_fortune(int index) {
    fortunes[index].is_active = 1;
}

char *get_random_fortune() {
    int i;
    char *result = NULL;

    for (i = 0; i < num_fortunes; i++) {
        if (fortunes[i].is_active) {
            result = fortunes[i].text;
            break;
        }
    }

    if (!result) {
        printf("Error: no active fortunes.\n");
        exit(1);
    }

    return result;
}

int main() {
    srand(time(NULL));
    init_fortunes();

    while (1) {
        char *fortune = get_random_fortune();
        printf("%s\n", fortune);

        int choice;
        printf("Press 1 to deactivate this fortune, any other key to continue.\n");
        scanf("%d", &choice);

        if (choice == 1) {
            deactivate_fortune(num_fortunes - 1);
            printf("Fortune deactivated.\n");
        }
    }

    return 0;
}