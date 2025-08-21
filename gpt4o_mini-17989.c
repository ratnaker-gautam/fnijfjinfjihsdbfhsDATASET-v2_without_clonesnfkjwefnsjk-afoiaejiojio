//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_NAME_LENGTH 100
#define CONFIG_FILE "fortunes.cfg"

typedef struct {
    char fortunes[MAX_FORTUNES][256];
    int count;
} FortuneTeller;

void load_fortunes(FortuneTeller *ft) {
    FILE *file = fopen(CONFIG_FILE, "r");
    if (!file) {
        perror("Could not open fortunes configuration file");
        exit(EXIT_FAILURE);
    }

    ft->count = 0;
    while (fgets(ft->fortunes[ft->count], sizeof(ft->fortunes[0]), file) != NULL && ft->count < MAX_FORTUNES) {
        ft->fortunes[ft->count][strcspn(ft->fortunes[ft->count], "\n")] = 0; // Remove newline
        ft->count++;
    }

    fclose(file);
}

void tell_fortune(FortuneTeller *ft, const char *name) {
    if (ft->count == 0) {
        printf("No fortunes available.\n");
        return;
    }

    srand(time(NULL));
    int random_index = rand() % ft->count;
    printf("Here is your fortune, %s: %s\n", name, ft->fortunes[random_index]);
}

void get_name(char *name) {
    printf("Please enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline
}

int main() {
    FortuneTeller fortune_teller = {0};
    char name[MAX_NAME_LENGTH];

    load_fortunes(&fortune_teller);

    printf("Welcome to the Automated Fortune Teller!\n");

    get_name(name);
    tell_fortune(&fortune_teller, name);

    printf("Would you like to ask for another fortune? (yes/no): ");
    char response[10];
    
    while (1) {
        fgets(response, sizeof(response), stdin);
        response[strcspn(response, "\n")] = 0; // Remove newline

        if (strcmp(response, "yes") == 0) {
            tell_fortune(&fortune_teller, name);
        } else if (strcmp(response, "no") == 0) {
            printf("Thank you for using the Automated Fortune Teller. Goodbye, %s!\n", name);
            break;
        } else {
            printf("Please answer with 'yes' or 'no': ");
        }
    }

    return 0;
}