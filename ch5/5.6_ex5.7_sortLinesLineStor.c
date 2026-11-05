// Sorts input lines like sortLinesAlloc.c, but readlines stores them in an array supplied by main (linestor) instead of calling alloc.
// A char pointer (p) tracks the next free position, so there is no function call per line.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAXLINES 5000 // Max number of lines to be sorted
#define MAXLEN 1000   // Max length of any input line
#define MAXSTOR 10000 // Size of the line storage

char *lineptr[MAXLINES];
char linestor[MAXSTOR]; // Storage supplied by main's file instead of allocbuf

int readlines(char *lineptr[], char *linestor, int maxlines);
void writelines(char *lineptr[], int nlines);
void myqsort(char *v[], int left, int right);
int mgetline(char *s, int lim);

// Sorts input lines.
int main(void)
{
    int nlines;

    if ((nlines = readlines(lineptr, linestor, MAXLINES)) >= 0)
    {
        myqsort(lineptr, 0, nlines - 1);
        writelines(lineptr, nlines);
        return 0;
    }
    else
    {
        printf("error: input too big to sort\n");
        return 1;
    }
}

// Reads input lines into linestor, returns the number of lines.
int readlines(char *lineptr[], char *linestor, int maxlines)
{
    int len, nlines;
    char line[MAXLEN];
    char *p = linestor;                  // Next free position
    char *linestop = linestor + MAXSTOR; // End of the storage

    nlines = 0;
    while ((len = mgetline(line, MAXLEN)) > 0)
    {
        if (nlines >= maxlines || p + len > linestop)
            return -1;
        else
        {
            line[len - 1] = '\0'; // Delete newline
            strcpy(p, line);
            lineptr[nlines++] = p;
            p += len; // Move past this line and its '\0'
        }
    }
    return nlines;
}

// Writes output lines.
void writelines(char *lineptr[], int nlines)
{
    int i;

    for (i = 0; i < nlines; i++)
        printf("%s\n", lineptr[i]);
}

// Interchanges v[i] and v[j].
void swap(char *v[], int i, int j)
{
    char *temp;

    temp = v[i];
    v[i] = v[j];
    v[j] = temp;
}

// Sorts v[left]...v[right] into increasing order.
void myqsort(char *v[], int left, int right)
{
    int i, last;

    if (left >= right)
        return;

    swap(v, left, (left + right) / 2);
    last = left;
    for (i = left + 1; i <= right; i++)
        if (strcmp(v[i], v[left]) < 0)
            swap(v, ++last, i);
    swap(v, left, last);
    myqsort(v, left, last - 1);
    myqsort(v, last + 1, right);
}

// Reads a line into s (newline is always kept), returns its length.
int mgetline(char *s, int lim)
{
    int c = 0, i;

    for (i = 0; i < lim - 2 && (c = getchar()) != EOF && c != '\n'; ++i)
        s[i] = c;
    if (c == '\n' || (c == EOF && i > 0))
        s[i++] = '\n';
    s[i] = '\0';
    return i;
}
