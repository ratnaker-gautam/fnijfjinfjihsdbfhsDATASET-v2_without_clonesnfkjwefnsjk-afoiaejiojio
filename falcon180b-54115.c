//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

typedef struct {
    char *text;
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int num_fortunes = 0;

void read_fortunes(char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error: could not open fortune file.\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        }

        fortunes[num_fortunes].text = strdup(line);
        fortunes[num_fortunes].length = len;
        ++num_fortunes;
    }

    fclose(file);
}

void print_fortune(Fortune *fortune) {
    printf("%s\n", fortune->text);
}

void cyberpunk_theme() {
    printf("\n");
    printf("        _____ __ __\n");
    printf("   ___ / ___// //_\\ \\____ \\\n");
    printf("  / _ \\\\__ \\/  _ \\\\ \\_  /\\ \\\n");
    printf(" /  __/ /__ \\ \\_/ /\\ \\/ /\\ \\\n");
    printf("/_____/_____/\\___,_\\\\_/  \\_\n");
    printf("\n");
    printf("        _____ __ __\n");
    printf("   ___ / ___// //_\\ \\____ \\\n");
    printf("  / _ \\\\__ \\/  _ \\\\ \\_  /\\ \\\n");
    printf(" /  __/ /__ \\ \\_/ /\\ \\/ /\\ \\\n");
    printf("/_____/_____/\\___,_\\\\_/  \\_\n");
}

int main() {
    srand(time(NULL));

    read_fortunes("fortunes.txt");

    cyberpunk_theme();

    int choice;
    do {
        printf("Select an option:\n");
        printf("1. Get a random fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            int index = rand() % num_fortunes;
            print_fortune(&fortunes[index]);
            break;

        case 2:
            exit(0);

        default:
            printf("Invalid option.\n");
        }
    } while (1);

    return 0;
}