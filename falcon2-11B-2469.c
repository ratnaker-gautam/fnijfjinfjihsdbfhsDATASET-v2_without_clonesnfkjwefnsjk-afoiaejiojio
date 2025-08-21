//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char email[100];
    printf("Enter the email address: ");
    scanf("%s", email);
    int n = strlen(email);
    int spam_score = 0;

    // Check for spam keywords
    if (strstr(email, "$$$") || strstr(email, "free") || strstr(email, "buy") || strstr(email, "offer"))
    {
        spam_score++;
    }

    // Check for spam characters
    if (strstr(email, "!") || strstr(email, "@") || strstr(email, "#") || strstr(email, "$") || strstr(email, "%"))
    {
        spam_score++;
    }

    // Check for repeated characters
    if (strstr(email, "aa") || strstr(email, "bb") || strstr(email, "cc") || strstr(email, "dd") || strstr(email, "ee") || strstr(email, "ff") || strstr(email, "gg") || strstr(email, "hh") || strstr(email, "ii") || strstr(email, "jj") || strstr(email, "kk") || strstr(email, "ll") || strstr(email, "mm") || strstr(email, "nn") || strstr(email, "oo") || strstr(email, "pp") || strstr(email, "qq") || strstr(email, "rr") || strstr(email, "ss") || strstr(email, "tt") || strstr(email, "uu") || strstr(email, "vv") || strstr(email, "ww") || strstr(email, "xx") || strstr(email, "yy") || strstr(email, "zz"))
    {
        spam_score++;
    }

    // Check for uppercase letters
    if (strstr(email, "A") || strstr(email, "B") || strstr(email, "C") || strstr(email, "D") || strstr(email, "E") || strstr(email, "F") || strstr(email, "G") || strstr(email, "H") || strstr(email, "I") || strstr(email, "J") || strstr(email, "K") || strstr(email, "L") || strstr(email, "M") || strstr(email, "N") || strstr(email, "O") || strstr(email, "P") || strstr(email, "Q") || strstr(email, "R") || strstr(email, "S") || strstr(email, "T") || strstr(email, "U") || strstr(email, "V") || strstr(email, "W") || strstr(email, "X") || strstr(email, "Y") || strstr(email, "Z"))
    {
        spam_score++;
    }

    // Check for special characters
    if (strstr(email, "@") || strstr(email, "#") || strstr(email, "$") || strstr(email, "%") || strstr(email, "&") || strstr(email, "^") || strstr(email, "*") || strstr(email, "(") || strstr(email, ")"))
    {
        spam_score++;
    }

    // Check for too many numbers
    if (strstr(email, "111") || strstr(email, "222") || strstr(email, "333") || strstr(email, "444") || strstr(email, "555") || strstr(email, "666") || strstr(email, "777") || strstr(email, "888") || strstr(email, "999") || strstr(email, "000"))
    {
        spam_score++;
    }

    if (spam_score > 0)
    {
        printf("This email is spam!\n");
    }
    else
    {
        printf("This email is not spam.\n");
    }

    return 0;
}