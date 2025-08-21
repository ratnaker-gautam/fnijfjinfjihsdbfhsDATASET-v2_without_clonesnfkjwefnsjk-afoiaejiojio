//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: sophisticated
#include <stdio.h>
#include <string.h>

int main()
{
    char str[200];
    printf("Enter a message: ");
    fgets(str, 200, stdin);

    // Spam detection using multiple techniques
    int flag = 0;

    // Keyword detection
    char* keywords[] = {"free", "lottery", "miracle", "prize"};
    for (int i = 0; i < 4; i++)
    {
        if (strstr(str, keywords[i]) != NULL)
        {
            flag = 1;
        }
    }

    // Subject header analysis
    char* subject = strstr(str, "Subject:");
    if (subject)
    {
        char subject_content[200];
        strncpy(subject_content, subject + 8, 200);
        if (strstr(subject_content, "urgent") || strstr(subject_content, "important") || strstr(subject_content, "special"))
        {
            flag = 1;
        }
    }

    // Message body analysis
    char* body = strstr(str, "Dear");
    if (body)
    {
        char body_content[200];
        strncpy(body_content, body + 5, 200);
        if (strstr(body_content, "attach") || strstr(body_content, "click") || strstr(body_content, "buy") || strstr(body_content, "invest"))
        {
            flag = 1;
        }
    }

    // Conclusion
    if (flag)
    {
        printf("Your message is suspected to be spam.\n");
    }
    else
    {
        printf("Your message is not suspected to be spam.\n");
    }

    return 0;
}