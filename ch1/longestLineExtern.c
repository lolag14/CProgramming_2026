#include <stdio.h>

#define MAXLINE 1000

int max;			   /* maximum length seen so far */
char line[MAXLINE];	   /* current input line */
char longest[MAXLINE]; /* longest line saved here */

int mgetline(void);
void copy(void);

// Print the longest input line but with external functions
int main()
{
	int len; /* current line length */
	extern int max;
	extern char longest[];
	max = 0;
	while ((len = mgetline()) > 0)
	{
		if (len > max)
		{
			max = len;
			copy();
		}
	}
	if (max > 0)
	{
		printf("%s", longest);
	}
	return 0;
}

int mgetline(void)
{
	int c, i;
	extern char line[];
	for (i = 0; i < MAXLINE - 1 && (c = getchar()) != EOF && c != '\n'; ++i)
	{
		line[i] = c;
	}
	if (c == '\n')
	{
		line[i] = c;
		++i;
	}
	line[i] = '\0';
	return i;
}

void copy(void)
{
	int i;
	extern char line[], longest[];
	i = 0;
	while ((longest[i] = line[i]) != '\0')
	{
		++i;
	}
}
