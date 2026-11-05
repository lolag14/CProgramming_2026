#include <stdio.h>
#include <string.h>

/* itoa: convert n to characters in s */
void itoa(int n, char s[])
{
	int i, sign;

	if ((sign = n) < 0) /* record sign */
		n = -n;			/* make n positive */
	i = 0;
	do
	{						   /* generate digits in reverse order */
		s[i++] = n % 10 + '0'; /* get next digit */
	} while ((n /= 10) > 0); /* delete it */
	if (sign < 0)
		s[i++] = '-';
	s[i] = '\0';
	reverse(s);
}

/* reverse: reverse string s in place */
void reverse(char s[])
{
	int c, i, j;
	for (i = 0, j = strlen(s) - 1; i < j; i++, j--)
	{
		c = s[i];
		s[i] = s[j];
		s[j] = c;
	}
}

/* itob: convert n to base b representation in s */
void itob(int n, char s[], int b)
{
	int i = 0, sign;
	unsigned int un;
	if (b < 2 || b > 36)
	{
		s[0] = '\0';
		return;
	}
	sign = n;
	if (n < 0)
		un = -n;
	else
		un = n;
	do
	{
		int digit = un % b;
		s[i++] = (digit < 10) ? digit + '0' : digit - 10 + 'A';
	} while ((un /= b) > 0);
	if (sign < 0)
		s[i++] = '-';
	s[i] = '\0';
	reverse(s);
}

int main()
{
	char s[100];
	itoa(-12345, s);
	printf("itoa(-12345) = %s\n", s);

	itob(255, s, 16);
	printf("itob(255, s, 16) = %s\n", s);

	return 0;
}
