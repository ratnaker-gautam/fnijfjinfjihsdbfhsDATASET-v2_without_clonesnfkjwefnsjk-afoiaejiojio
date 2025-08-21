//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: accurate
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

struct Fortune {
    char *text;
    int length;
};

void generateFortune() {
    struct Fortune fortune = {"", 0};
    FILE *file = fopen("fortunes.txt", "r");
    char line[100];
    if (!file) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), file)) {
        fortune.text = realloc(fortune.text, fortune.length + strlen(line) + 1);
        strcat(fortune.text, line);
        fortune.length += strlen(line);
    }
    fclose(file);
}

void printFortune(struct Fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    srand(time(NULL));
    int choice;
    struct Fortune fortune;
    char *fortunes[] = {"You will meet someone special today. ",
                        "A financial windfall is coming your way. ",
                        "Travel is in your future. ",
                        "Good health will be yours. ",
                        "You will receive a surprise gift. ",
                        "Success is just around the corner. ",
                        "A new opportunity will present itself. ",
                        "Your hard work will pay off. ",
                        "Love is in the air. ",
                        "A long-awaited dream will come true. "};
    generateFortune();
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please choose a category:\n");
    printf("1. Love\n2. Money\n3. Travel\n4. Health\n5. Surprise\n");
    scanf("%d", &choice);
    switch (choice) {
        case 1:
            fortune.text = fortunes[0];
            break;
        case 2:
            fortune.text = fortunes[1];
            break;
        case 3:
            fortune.text = fortunes[2];
            break;
        case 4:
            fortune.text = fortunes[3];
            break;
        case 5:
            fortune.text = fortunes[4];
            break;
        default:
            printf("Invalid choice.\n");
            return 1;
    }
    printFortune(fortune);
    return 0;
}