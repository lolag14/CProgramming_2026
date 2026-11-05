// Returns 1 if string t occurs at the end of string s, and 0 otherwise.
#include <stdio.h>

#define MAXLINE 1000

int mgetline(char s[], int lim);
int strend(char *s, char *t);
int mystrlen(char *t);

int main(void)
{
    char s[MAXLINE], t[MAXLINE];
    int ret;

    putchar('s');
    putchar(':');
    mgetline(s, MAXLINE);
    putchar('t');
    putchar(':');
    mgetline(t, MAXLINE);

    ret = strend(s, t);
    printf("%d\n", ret);
    return 0;
}

// Returns 1 if t occurs at the end of s, 0 otherwise.
int strend(char *s, char *t)
{
    int ls = mystrlen(s), lt = mystrlen(t);

    if (lt > ls)
        return 0;

    s += ls - lt; // Point s at the last lt characters
    while (*t != '\0')
        if (*s++ != *t++)
            return 0;
    return 1;
}

// Returns the length of t, pointer version.
int mystrlen(char *t)
{
    char *p = t;

    while (*p)
        p++;
    return (int)(p - t);
}

// Reads a line into s without the newline, returns its length.
int mgetline(char s[], int lim)
{
    int c = 0, i;

    for (i = 0; i < lim - 1 && (c = getchar()) != EOF && c != '\n'; ++i)
        s[i] = c;
    s[i] = '\0';
    return i;
}
