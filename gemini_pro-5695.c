//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#define MAX_STR_LEN 256
#define MAX_NUM_PATTERNS 10

char *patterns[MAX_NUM_PATTERNS] = {
    "\\b(viagra|cialis|levitra)\\b",
    "\\b(rolex|cartier|breitling)\\b",
    "\\b(meet|date|sex)\\b",
    "\\b(money|cash|loan)\\b",
    "\\b(free|trial|offer)\\b",
    "\\b((?!offer|free|trial).+)\\s+((?!offer|free|trial).+) offer\\b",
    "\\b(weight loss|diet)\\b",
    "\\b(make money|earn money)\\b",
    "\\b(hair growth|baldness)\\b",
    "\\b(acne|skin care)\\b",
};

int check_patterns(char *str)
{
    int i, ret;
    regex_t regex;
    regmatch_t match;

    for (i = 0; i < MAX_NUM_PATTERNS; i++)
    {
        ret = regcomp(&regex, patterns[i], REG_ICASE | REG_EXTENDED);
        if (ret != 0)
        {
            fprintf(stderr, "Error compiling regex: %s\n", patterns[i]);
            return -1;
        }

        ret = regexec(&regex, str, 1, &match, 0);
        regfree(&regex);
        if (ret == 0)
        {
            return 1;
        }
    }

    return 0;
}

int main()
{
    char str[MAX_STR_LEN];
    int result;

    while (1)
    {
        printf("Enter a message to check for spam: ");
        fgets(str, MAX_STR_LEN, stdin);

        result = check_patterns(str);

        if (result == 1)
        {
            printf("The message contains spam.\n");
        }
        else
        {
            printf("The message is spam-free.\n");
        }

        printf("\nContinue checking for spam? (Y/N): ");
        if (getchar() == 'N')
        {
            break;
        }
        getchar();
    }

    return 0;
}