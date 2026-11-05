#include <stdio.h>
#include <string.h>

/* trim: remove trailing blanks, tabs, newlines */
int trim(char s[])
{
	int n;
	for (n = strlen(s) - 1; n >= 0; n--)
	{
		if (s[n] != ' ' && s[n] != '\t' && s[n] != '\n')
			break;
	}
	s[n + 1] = '\0';
	return n;
}

int main() {
	char str[100] = "Hello, world!   \t\n";
	printf("Original: '%s'\n", str);
	int last = trim(str);
	printf("Trimmed:  '%s' (last non-blank at %d)\n", str, last);

	int a[] = {1, -2, 3, -4, 5};
	int n = sizeof(a)/sizeof(a[0]);
	printf("Positive elements: ");
	for (int i = 0; i < n; i++) {
		if (a[i] < 0) /* skip negative elements */
			continue;
		printf("%d ", a[i]); /* do positive elements */
	}
	printf("\n");
	return 0;
}
