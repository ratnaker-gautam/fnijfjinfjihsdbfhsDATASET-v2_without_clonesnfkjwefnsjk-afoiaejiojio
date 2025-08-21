//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LINES 10

char *fortunes[MAX_WORDS];
int fortune_count = 0;

void add_fortune(const char *fortune)
{
    if (fortune_count < MAX_WORDS)
    {
        fortunes[fortune_count] = strdup(fortune);
        fortune_count++;
    }
    else
    {
        printf("No more space left to add more fortunes.\n");
    }
}

void get_random_fortune()
{
    int random_index = rand() % fortune_count;
    printf("Your fortune is: %s\n", fortunes[random_index]);
}

int main(void)
{
    int i;
    for (i = 0; i < MAX_WORDS; i++)
        fortunes[i] = NULL;

    add_fortune("The future is not set in stone, but it can be glimpsed in the cards.");
    add_fortune("Your future is uncertain, but the cards will guide you.");
    add_fortune("The cards reveal a bright future for you.");
    add_fortune("Beware of danger in the shadows.");
    add_fortune("Success is near, but beware of false friends.");
    add_fortune("The cards reveal a time of change and growth for you.");
    add_fortune("Your future is bright, but beware of the pitfalls along the way.");
    add_fortune("The cards reveal a time of prosperity and happiness for you.");
    add_fortune("Beware of deceit and betrayal in the shadows.");
    add_fortune("The cards reveal a time of uncertainty and struggle for you.");

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please select your fortune:\n");

    while (1)
    {
        printf("1. Random fortune\n");
        printf("2. Add a new fortune\n");
        printf("3. Print all fortunes\n");
        printf("4. Quit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                get_random_fortune();
                break;
            case 2:
                printf("Enter your fortune: ");
                fgets(fortunes[fortune_count], sizeof(fortunes[fortune_count]), stdin);
                add_fortune(fortunes[fortune_count]);
                break;
            case 3:
                printf("Current fortunes:\n");
                for (i = 0; i < fortune_count; i++)
                    printf("%d. %s\n", i + 1, fortunes[i]);
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}