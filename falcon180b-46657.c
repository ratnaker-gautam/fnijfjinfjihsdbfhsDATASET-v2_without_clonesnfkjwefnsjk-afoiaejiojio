//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 1000
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} fortune;

void generate_fortunes() {
    FILE *fortunes_file = fopen("fortunes.txt", "w");
    if (fortunes_file == NULL) {
        printf("Error: could not create fortunes file.\n");
        exit(1);
    }
    
    srand(time(NULL));
    for (int i = 0; i < MAX_FORTUNES; i++) {
        fortune fortune = {0};
        int fortune_length = rand() % MAX_FORTUNE_LENGTH + 1;
        for (int j = 0; j < fortune_length; j++) {
            char c = rand() % 26 + 'a';
            fortune.text[j] = c;
        }
        fortune.length = fortune_length;
        
        fprintf(fortunes_file, "%s\n", fortune.text);
    }
    
    fclose(fortunes_file);
}

void tell_fortune() {
    char input[MAX_FORTUNE_LENGTH];
    printf("Enter your name: ");
    scanf("%s", input);
    
    FILE *fortunes_file = fopen("fortunes.txt", "r");
    if (fortunes_file == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }
    
    fortune fortunes[MAX_FORTUNES];
    int num_fortunes = 0;
    while (fscanf(fortunes_file, "%s", fortunes[num_fortunes].text)!= EOF) {
        fortunes[num_fortunes].length = strlen(fortunes[num_fortunes].text);
        num_fortunes++;
    }
    fclose(fortunes_file);
    
    int index = rand() % num_fortunes;
    printf("Your fortune: %s\n", fortunes[index].text);
}

int main() {
    generate_fortunes();
    tell_fortune();
    
    return 0;
}