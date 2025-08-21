//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_fortune();

int main()
{
    srand(time(0));
    generate_fortune();
    return 0;
}

void generate_fortune()
{
    int fortune_num;
    char fortune_str[50];
    int i;

    fortune_num = rand() % 8 + 1;

    switch (fortune_num)
    {
        case 1:
            strcpy(fortune_str, "Your fortune: You will find a penny in the street.");
            break;
        case 2:
            strcpy(fortune_str, "Your fortune: You will receive an unexpected phone call.");
            break;
        case 3:
            strcpy(fortune_str, "Your fortune: You will meet a new friend today.");
            break;
        case 4:
            strcpy(fortune_str, "Your fortune: You will find love in the most unlikely place.");
            break;
        case 5:
            strcpy(fortune_str, "Your fortune: You will have good luck all day.");
            break;
        case 6:
            strcpy(fortune_str, "Your fortune: You will find success in your current project.");
            break;
        case 7:
            strcpy(fortune_str, "Your fortune: You will experience a new adventure.");
            break;
        case 8:
            strcpy(fortune_str, "Your fortune: You will have a great day!");
            break;
        default:
            strcpy(fortune_str, "Your fortune: An error occurred. Please try again.");
    }

    printf("Your fortune: %s\n", fortune_str);

    if (fortune_num == 8)
    {
        generate_fortune();
    }
}