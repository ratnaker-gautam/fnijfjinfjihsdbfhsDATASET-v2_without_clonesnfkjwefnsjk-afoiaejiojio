//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>

/* beautify: make html pretty */
char *beautify(char *html, char *indent) {
  char *p, *q, *r, *s, *t, *u, *v, *w, *x, *y, *z;
  int i, j, k, l, m, n, o, wsl;
  // remove whitespace from the beginning
  while (*html == ' ') {
    html++;
  }
  // beautify
  p = html;
  q = r = s = t = u = v = w = x = y = z = 0;
  i = j = k = l = m = n = o = wsl = 0;
  while (*p) {
    q = strchr(p, '<');
    if (q) {
      r = strchr(q + 1, '>');
      if (r) {
        s = strstr(q, "<!--");
        if (s) {
          t = strstr(s + 4, "-->");
          if (t) {
            v = s + 4;
            u = t;
          } else {
            v = 0;
            u = 0;
          }
        } else {
          v = q + 1;
          u = r;
        }
      } else {
        v = 0;
        u = 0;
      }
    } else {
      q = 0;
      r = 0;
      v = 0;
      u = 0;
    }
    if (v) {
      w = strstr(v, " ");
      if (w) {
        x = strstr(w + 1, "=");
        if (x) {
          y = strchr(x + 1, '\"');
          if (y) {
            z = strchr(y + 1, '\"');
            if (z) {
              j = z - y - 1;
            } else {
              j = 0;
            }
          } else {
            j = 0;
          }
        } else {
          j = 0;
        }
      } else {
        j = 0;
      }
    } else {
      j = 0;
    }
    if (s) {
      i = 1;
    } else {
      i = 0;
    }
    if (k && i == 0) {
      l++;
    } else {
      l = 0;
    }
    if (k && i == 1) {
      m++;
    } else {
      m = 0;
    }
    if (*p == '<' && *q == '/' && *u == '>') {
      k--;
    }
    if (wsl > 0) {
      n++;
    }
    if (*p == '<' && *q && *r) {
      if (*q == '/' && *u == '>') {
        k--;
        printf("\n");
        for (o = 0; o < k; o++) {
          printf("%s    ", indent);
        }
      } else {
        if (i == 0) {
          k++;
        }
        printf("\n");
        for (o = 0; o < k; o++) {
          printf("%s    ", indent);
        }
        printf("<%s ", v);
        if (j > 0) {
          printf("%s=\"%s\" ", w + 1, y + 1);
        }
        printf(">");
        if (i == 1) {
          k++;
        }
      }
      n = 0;
    } else {
      if (n > 70) {
        printf("\n");
        for (o = 0; o < k; o++) {
          printf("%s    ", indent);
        }
        n = 0;
      }
      if (l > 0) {
        printf(" ");
      }
      printf("%s", p);
      n++;
    }
    if (i == 1) {
      k--;
    }
    p++;
  }
  printf("\n");
  return html;
}

int main() {
  char *html = "<html><head><title>Beautify HTML</title></head><body><h1>Hello, world!</h1><p>This is a paragraph.</p><ul><li>Item 1</li><li>Item 2</li><li>Item 3</li></ul></body></html>";
  char *indent = "  ";
  char *result = beautify(html, indent);
  printf("%s\n", result);
  return 0;
}