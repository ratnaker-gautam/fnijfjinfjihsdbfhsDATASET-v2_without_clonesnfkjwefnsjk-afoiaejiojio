//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int num_fortunes;

void generate_fortunes() {
    char input_buffer[MAX_FORTUNE_LENGTH];
    FILE *input_file;

    input_file = fopen("fortunes.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    num_fortunes = 0;
    while (fgets(input_buffer, sizeof(input_buffer), input_file)!= NULL) {
        if (num_fortunes >= MAX_FORTUNES) {
            printf("Error: too many fortunes in file.\n");
            exit(1);
        }
        fortunes[num_fortunes].length = strlen(input_buffer);
        strncpy(fortunes[num_fortunes].text, input_buffer, fortunes[num_fortunes].length);
        num_fortunes++;
    }

    fclose(input_file);
}

void print_fortune(int index) {
    printf("%s\n", fortunes[index].text);
}

int main() {
    srand(time(NULL));

    generate_fortunes();

    int choice;
    do {
        printf("Enter your choice (1-9): ");
        scanf("%d", &choice);
        if (choice < 1 || choice > num_fortunes) {
            printf("Invalid choice.\n");
        }
    } while (choice < 1 || choice > num_fortunes);

    print_fortune(choice - 1);

    return 0;
}