//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOVE 100
#define MAX_POEMS 10

struct poem {
    char *title;
    char *text;
    int love;
};

int main() {
    struct poem poems[MAX_POEMS];
    int i, j, love;
    char line[100];

    // Initialize poems
    for (i = 0; i < MAX_POEMS; i++) {
        poems[i].title = (char *)malloc(20 * sizeof(char));
        poems[i].text = (char *)malloc(100 * sizeof(char));
        poems[i].love = 0;
    }

    // Read poems from file
    FILE *fp = fopen("poems.txt", "r");
    if (fp == NULL) {
        perror("Failed to open poems.txt");
        return 1;
    }
    for (i = 0; i < MAX_POEMS; i++) {
        fgets(line, 100, fp);
        sscanf(line, "%s %s", poems[i].title, poems[i].text);
        love = strlen(poems[i].text) * 10;
        poems[i].love = love;
    }
    fclose(fp);

    // Analyze poems
    for (i = 0; i < MAX_POEMS; i++) {
        for (j = i + 1; j < MAX_POEMS; j++) {
            if (strcmp(poems[i].title, poems[j].title) == 0) {
                printf("The same title found: %s\n", poems[i].title);
                poems[i].love += poems[j].love;
                break;
            }
        }
    }

    // Print results
    for (i = 0; i < MAX_POEMS; i++) {
        printf("Poem %d: %s (%.1f love points)\n", i, poems[i].title, poems[i].love / 10.0);
    }

    // Free memory
    for (i = 0; i < MAX_POEMS; i++) {
        free(poems[i].title);
        free(poems[i].text);
    }

    return 0;
}