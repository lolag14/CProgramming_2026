// Reads free-format integers one per call, returning each number through a pointer.
// Example input: 12 -7 +30 abc 4 (stops at "abc").
#include <stdio.h>
#include <ctype.h>

#define SIZE 10
#define BUFSIZE 100

int getch(void);
void ungetch(int);

// Gets the next integer from input into *pn.
// Returns EOF, 0 (not a number) or a positive value (a number was read).
int getint(int *pn)
{
    int c, sign;

    while (isspace(c = getch())) // Skip white space
        ;

    if (!isdigit(c) && c != EOF && c != '+' && c != '-')
    {
        ungetch(c); // It's not a number
        return 0;
    }

    sign = (c == '-') ? -1 : 1;
    if (c == '+' || c == '-')
        c = getch();

    for (*pn = 0; isdigit(c); c = getch())
        *pn = 10 * *pn + (c - '0');

    *pn *= sign;
    if (c != EOF)
        ungetch(c);
    return c;
}

int main(void)
{
    int n, i, count, array[SIZE];

    // &array[n] is the address where getint stores the next number
    for (n = 0; n < SIZE && getint(&array[n]) > 0; n++)
        ;

    count = n;
    printf("read %d numbers:", count);
    for (i = 0; i < count; i++)
        printf(" %d", array[i]);
    printf("\n");
    return 0;
}

char buf[BUFSIZE]; // Buffer for ungetch
int bufp = 0;      // Next free position in buf

// Gets a (possibly pushed back) character.
int getch(void)
{
    return (bufp > 0) ? buf[--bufp] : getchar();
}

// Pushes a character back on input.
void ungetch(int c)
{
    if (bufp >= BUFSIZE)
        printf("ungetch: too many characters\n");
    else
        buf[bufp++] = c;
}
