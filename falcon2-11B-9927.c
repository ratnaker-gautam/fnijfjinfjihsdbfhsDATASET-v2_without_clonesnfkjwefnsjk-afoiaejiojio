//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

int check_spam(const char *input_string);

int main()
{
    const char input_file[] = "sample_emails.txt";
    FILE *fp = fopen(input_file, "r");

    if (fp == NULL)
    {
        printf("Error opening input file.\n");
        return 1;
    }

    char buffer[1000];
    while (fgets(buffer, sizeof(buffer), fp))
    {
        int result = check_spam(buffer);
        if (result == 1)
        {
            printf("SPAM: %s\n", buffer);
        }
        else
        {
            printf("NOT SPAM: %s\n", buffer);
        }
    }

    fclose(fp);
    return 0;
}

int check_spam(const char *input_string)
{
    regex_t regex;
    if (regcomp(&regex, "([A-Z]{2,4}[0-9]{2,4})|([A-Z]{1,2}[0-9]{4})|([0-9]{6})|(BILLING|BILL|BILLING[A-Z]{2,3})", REG_EXTENDED)!= 0)
    {
        return -1;
    }

    regmatch_t matches[16];
    int result = regexec(&regex, input_string, 16, matches, 0);

    if (result == 0)
    {
        return 0;
    }

    regfree(&regex);

    return 1;
}