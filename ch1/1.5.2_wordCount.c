#include <stdio.h>

// count characters in input ; 1st version
void version1() {
	long nc;
	nc = 0;
	while(getchar() != EOF)
		++nc;
	printf("%ld\n", nc);
}

// count characters in input ; 2nd version
void version2() {
	double nc;
	for(nc = 0; getchar() != EOF; ++nc)
		; // null statement
	printf("%.0f\n", nc);
}

int main() {
	printf("Version 1 (long):\n");
	version1();
	// Uncomment below to run version 2 instead
	// printf("Version 2 (double):\n");
	// version2();
	return 0;
}
