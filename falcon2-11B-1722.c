//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify(char* html) {
    int i, j, len, n;
    char ch[1000];
    char* p, *q;

    len = strlen(html);
    n = len;

    for(i = 0; i < len; i++) {
        ch[i] = html[i];

        if(html[i] == '<' && html[i + 1] == '!') {
            n--;
            html[i] = '\0';
            html[i + 1] = '\0';
        }
    }

    ch[n] = '\0';

    for(i = 0, p = html, q = ch; *p && *q; i++) {
        if(*p == '<' && *q == '<' && (p[1] == '!' || p[1] == '=')) {
            *q++ = '&lt;';
            *p++ = '&lt;';
        } else if(*p == '<' && *q == '!') {
            *q++ = '&amp;';
            *p++ = '&amp;';
        } else if(*p == '&' && *q == '&' && *(p + 1) == '#' && *(q + 1) == '#') {
            *q++ = '&amp;';
            *p++ = '&amp;';
        } else {
            q[0] = *p;
            p++;
        }
    }

    q = ch;
    for(i = 0; i < n; i++) {
        printf("%c", q[i]);
    }
}

int main() {
    char html[] = "<html> <head> <title>Hello World!</title> </head> <body> <p>Hello World!</p> </body> </html>";
    printf("%s", html);
    beautify(html);
    return 0;
}