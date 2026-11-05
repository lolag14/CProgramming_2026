/**
 * getop.c - get next operator or numeric operand
 **/
#include <ctype.h>
#include <stdio.h>
#include "calc.h"

int getop(char s[])
{
    int i = 0;
    int c;

    while ((c = getch()) == ' ' || c == '\t')
        ;
    if (c == '-')
    {
        int next = getch();
        if (isdigit(next) || next == '.')
        {
            s[i++] = '-';
            c = next;
        }
        else
        {
            if (next != EOF)
                ungetch(next);
            return '-';
        }
    }
    else if (!isdigit(c) && c != '.')
    {
        return c; /* not a number */
    }
    if (isdigit(c))
    {
        s[i++] = c;
        while (isdigit(c = getch()))
            s[i++] = c;
    }
    if (c == '.') /* collect fraction part */
    {
        s[i++] = c;
        while (isdigit(c = getch()))
            s[i++] = c;
    }
    s[i] = '\0';
    if (c != EOF)
        ungetch(c);
    return NUMBER;
}
