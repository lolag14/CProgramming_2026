// Sorts input lines into alphabetic order by exchanging pointers, storing lines with a simple allocator (alloc).
// Input ends with EOF (Ctrl+Z then Enter on Windows).
#define _CRT_SECURE_NO_WARNINGS // Allow strcpy in Visual Studio
#include <stdio.h>
#include <string.h>

#define MAXLINES 5000   // Max number of lines to be sorted
#define MAXLEN 1000     // Max length of any input line
#define ALLOCSIZE 10000 // Size of available space

char *lineptr[MAXLINES]; // Pointers to text lines

int readlines(char *lineptr[], int nlines);
void writelines(char *lineptr[], int nlines);
void myqsort(char *v[], int left, int right);
int mgetline(char *s, int lim);
char *alloc(int n);

// Sorts input lines.
int main(void)
{
    int nlines; // Number of input lines read

    if ((nlines = readlines(lineptr, MAXLINES)) >= 0)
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

// Reads input lines and stores each one with alloc.
int readlines(char *lineptr[], int maxlines)
{
    int len, nlines;
    char *p, line[MAXLEN];

    nlines = 0;
    while ((len = mgetline(line, MAXLEN)) > 0)
    {
        if (nlines >= maxlines || (p = alloc(len)) == NULL)
            return -1;
        else
        {
            line[len - 1] = '\0'; // Delete newline
            strcpy(p, line);
            lineptr[nlines++] = p;
        }
    }
    return nlines;
}

// Writes output lines.
void writelines(char *lineptr[], int nlines)
{
    while (nlines-- > 0)
        printf("%s\n", *lineptr++);
}

// Interchanges v[i] and v[j], only the pointers move.
void swap(char *v[], int i, int j)
{
    char *temp;

    temp = v[i];
    v[i] = v[j];
    v[j] = temp;
}

// Sorts v[left]...v[right] into increasing order (named myqsort to avoid clashing with stdlib qsort).
void myqsort(char *v[], int left, int right)
{
    int i, last;

    if (left >= right) // Do nothing if array contains fewer than two elements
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
    if (c == '\n' || (c == EOF && i > 0)) // Also accept a last line without '\n'
        s[i++] = '\n';
    s[i] = '\0';
    return i;
}

static char allocbuf[ALLOCSIZE]; // Storage for alloc
static char *allocp = allocbuf;  // Next free position

// Returns a pointer to n characters, or NULL if there is no room.
char *alloc(int n)
{
    if (allocbuf + ALLOCSIZE - allocp >= n) // It fits
    {
        allocp += n;
        return allocp - n; // Old p
    }
    else
        return NULL;
}

// Frees storage pointed to by p (must be freed in reverse order).
void afree(char *p)
{
    if (p >= allocbuf && p < allocbuf + ALLOCSIZE)
        allocp = p;
}
