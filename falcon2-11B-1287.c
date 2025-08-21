//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: imaginative
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<ctype.h>

void fortune() {
    srand(time(0));
    int random = rand() % 15;
    char *fortunes[] = {"You will find love today.",
                         "Your luck is about to change.",
                         "Your future is bright and filled with sunshine.",
                         "You will have a prosperous day.",
                         "You are destined for greatness.",
                         "Your heart's desire is about to be fulfilled.",
                         "You will be surrounded by good fortune.",
                         "The stars are aligned in your favor today.",
                         "Your future looks bright and full of potential.",
                         "You will find success and happiness in your endeavors.",
                         "You are destined for greatness and will achieve great things.",
                         "Your heart's desire is about to be fulfilled.",
                         "You will have a prosperous day and find love.",
                         "Your future is bright and filled with sunshine.",
                         "You will find love today."};
    
    switch(random) {
        case 0:
            printf("%s\n", fortunes[0]);
            break;
        case 1:
            printf("%s\n", fortunes[1]);
            break;
        case 2:
            printf("%s\n", fortunes[2]);
            break;
        case 3:
            printf("%s\n", fortunes[3]);
            break;
        case 4:
            printf("%s\n", fortunes[4]);
            break;
        case 5:
            printf("%s\n", fortunes[5]);
            break;
        case 6:
            printf("%s\n", fortunes[6]);
            break;
        case 7:
            printf("%s\n", fortunes[7]);
            break;
        case 8:
            printf("%s\n", fortunes[8]);
            break;
        case 9:
            printf("%s\n", fortunes[9]);
            break;
        case 10:
            printf("%s\n", fortunes[10]);
            break;
        case 11:
            printf("%s\n", fortunes[11]);
            break;
        case 12:
            printf("%s\n", fortunes[12]);
            break;
        case 13:
            printf("%s\n", fortunes[13]);
            break;
        case 14:
            printf("%s\n", fortunes[14]);
            break;
    }
}

int main() {
    fortune();
    return 0;
}