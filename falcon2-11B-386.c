//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void beautify(char *html) {
    int i, len;
    char *token;

    len = strlen(html);
    for (i = 0; i < len; i++) {
        if (html[i] == '<') {
            token = strstr(html + i, ">");
            if (token!= NULL) {
                *token = '\0';
                if (token[1] == '/') {
                    i++;
                    token++;
                    if (*token == '!') {
                        token++;
                        if (*token == '-') {
                            token++;
                            if (*token == '-') {
                                token++;
                                token += 2;
                            } else {
                                token += 1;
                            }
                        } else {
                            token++;
                        }
                    }
                    token[1] = '>';
                    token++;
                    beautify(token);
                    token = strstr(html + i, "</");
                    if (token!= NULL) {
                        *token = '\0';
                        token++;
                        if (*token == '!') {
                            token++;
                            if (*token == '-') {
                                token++;
                                if (*token == '-') {
                                    token++;
                                    token += 2;
                                } else {
                                    token += 1;
                                }
                            } else {
                                token++;
                            }
                        }
                        token[1] = 'b';
                        token++;
                        beautify(token);
                        token = strstr(html + i, " ");
                        if (token!= NULL) {
                            *token = '\0';
                            token++;
                            while (*token!= '\0') {
                                printf("%c", *token);
                                token++;
                            }
                            printf("\n");
                        }
                    }
                } else {
                    token++;
                    while (*token!= '\0') {
                        printf("%c", *token);
                        token++;
                    }
                    printf("\n");
                }
            } else {
                token = strstr(html + i, ">");
                if (token!= NULL) {
                    *token = '\0';
                    token++;
                    while (*token!= '\0') {
                        printf("%c", *token);
                        token++;
                    }
                    printf("\n");
                }
            }
        }
    }
}

int main() {
    char html[] = "<html><head><title>Hello World</title></head><body><h1>Hello World!</h1></body></html>";
    beautify(html);
    return 0;
}