//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void get_fortune();
void print_fortune();

int main() {
    char name[100];

    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);

    get_fortune();
    print_fortune();

    return 0;
}

void get_fortune() {
    srand(time(NULL));
    int r = rand() % 20 + 1;

    switch(r) {
        case 1:
            printf("You will find a four-leaf clover today!\n");
            break;
        case 2:
            printf("Beware of black cats crossing your path!\n");
            break;
        case 3:
            printf("Your lucky number is 7!\n");
            break;
        case 4:
            printf("You are in for a surprise!\n");
            break;
        case 5:
            printf("You will meet a new friend today.\n");
            break;
        case 6:
            printf("Your fortune cookie says: \"Believe in yourself!\"\n");
            break;
        case 7:
            printf("Your lucky color is blue!\n");
            break;
        case 8:
            printf("You will have a great day!\n");
            break;
        case 9:
            printf("You will find a penny on the street!\n");
            break;
        case 10:
            printf("Your favorite number is 13!\n");
            break;
        case 11:
            printf("You will win a small prize!\n");
            break;
        case 12:
            printf("You will have a restful night's sleep!\n");
            break;
        case 13:
            printf("Your fortune cookie says: \"Dream big!\"\n");
            break;
        case 14:
            printf("You will receive a phone call from a long-lost friend!\n");
            break;
        case 15:
            printf("You will find a dime on the street!\n");
            break;
        case 16:
            printf("You will have a productive day!\n");
            break;
        case 17:
            printf("Your lucky number is 9!\n");
            break;
        case 18:
            printf("You will meet your soulmate today!\n");
            break;
        case 19:
            printf("Your favorite color is green!\n");
            break;
        case 20:
            printf("You will have a romantic evening!\n");
            break;
        default:
            printf("Something unexpected will happen today!\n");
            break;
    }
}

void print_fortune() {
    printf("\nYour fortune for today is: %s\n", "");
}