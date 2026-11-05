#include <stdio.h>

#define MAXLINE 1000 /* maximum input line length */
#define LIMIT 80	 /* print lines longer than this */

int mgetline(char line[], int maxline);

/* print all input lines that are longer than 80 characters */
int main()
{
	int len;			/* length of the chunk just read */
	int total;			/* length of the current line so far */
	char line[MAXLINE]; /* current input line */
	total = 0;
	while ((len = mgetline(line, MAXLINE)) > 0)
	{
		if (line[len - 1] == '\n')
		{
			total += len - 1;
		}
		else
		{
			total += len;
		}
		if (total > LIMIT)
		{
			printf("%s", line);
		}
		if (line[len - 1] == '\n')
		{
			total = 0;
		}
	}
	return 0;
}

/* mgetline: read a line into s, return length */
int mgetline(char s[], int lim)
{
	int c, i;
	for (i = 0; i < lim - 1 && (c = getchar()) != EOF && c != '\n'; ++i)
	{
		s[i] = c;
	}
	if (c == '\n')
	{
		s[i] = c;
		++i;
	}
	s[i] = '\0';
	return i;
}
