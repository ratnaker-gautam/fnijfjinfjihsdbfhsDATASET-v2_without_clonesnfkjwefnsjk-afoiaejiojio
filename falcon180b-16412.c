//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_LUCKY_NUMBERS 10

typedef struct {
    char text[80];
    int lucky_numbers[MAX_LUCKY_NUMBERS];
    int num_lucky_numbers;
} Fortune;

void generate_fortune(Fortune *fortune) {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_LUCKY_NUMBERS; i++) {
        fortune->lucky_numbers[i] = rand() % 100;
    }
    fortune->num_lucky_numbers = i;

    strcpy(fortune->text, "Your lucky numbers are: ");
    int j = strlen(fortune->text);
    for (i = 0; i < fortune->num_lucky_numbers; i++) {
        j += sprintf(&fortune->text[j], "%d ", fortune->lucky_numbers[i]);
    }
    fortune->text[j] = '\0';
}

void print_fortune(Fortune *fortune) {
    printf("%s\n", fortune->text);
}

int main() {
    Fortune fortunes[MAX_FORTUNES];
    int num_fortunes = 0;

    while (num_fortunes < MAX_FORTUNES) {
        Fortune *new_fortune = malloc(sizeof(Fortune));
        if (new_fortune == NULL) {
            printf("Out of memory\n");
            exit(1);
        }

        generate_fortune(new_fortune);
        fortunes[num_fortunes++] = *new_fortune;

        free(new_fortune);
    }

    int choice;
    while (1) {
        printf("Enter your choice (0 to exit): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice >= num_fortunes) {
            printf("Invalid choice\n");
        } else {
            print_fortune(&fortunes[choice]);
        }
    }

    return 0;
}