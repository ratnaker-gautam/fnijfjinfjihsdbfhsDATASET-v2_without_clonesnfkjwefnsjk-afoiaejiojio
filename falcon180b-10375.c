//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 100

struct Fortune {
    char *text;
    int length;
};

void generate_fortunes() {
    FILE *fortunes_file = fopen("fortunes.txt", "w");

    if (fortunes_file == NULL) {
        printf("Error: Could not create fortunes file.\n");
        exit(1);
    }

    for (int i = 0; i < NUM_FORTUNES; i++) {
        char fortune_text[80];
        sprintf(fortune_text, "Your future holds %d golden coins.", rand() % 1000);
        fprintf(fortunes_file, "%s\n", fortune_text);
    }

    fclose(fortunes_file);
}

void tell_fortune(int fortune_index) {
    FILE *fortunes_file = fopen("fortunes.txt", "r");

    if (fortunes_file == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    rewind(fortunes_file);

    for (int i = 0; i < fortune_index; i++) {
        char line[80];
        fgets(line, sizeof(line), fortunes_file);
    }

    char fortune_text[80];
    fgets(fortune_text, sizeof(fortune_text), fortunes_file);

    printf("%s\n", fortune_text);

    fclose(fortunes_file);
}

int main() {
    srand(time(NULL));
    generate_fortunes();

    int choice;
    do {
        printf("Enter your choice (0 to quit): ");
        scanf("%d", &choice);

        if (choice >= 0 && choice < NUM_FORTUNES) {
            tell_fortune(choice);
        } else {
            printf("Invalid choice. Try again.\n");
        }
    } while (choice!= 0);

    return 0;
}