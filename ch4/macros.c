
#include <stdio.h>

// Macro substitution example
#define max(A, B) ((A) > (B) ? (A) : (B))

// Conditional inclusion example
#define DEBUG

int average(int x, int y) {
#ifdef DEBUG
	printf("<x=%d, y=%d>\n", x, y);
#endif
	return (x + y) / 2;
}

// #if, #elif, #else, #endif example
#define NATION 1

void print_greeting() {
#if NATION == 1
	printf("안녕하세요\n");
#elif NATION == 2
	printf("Hello world\n");
#else
	printf("other language\n");
#endif
}

int main() {
	int a = 10, b = 20;
	printf("max(%d, %d) = %d\n", a, b, max(a, b));
	printf("average(%d, %d) = %d\n", a, b, average(a, b));
	print_greeting();
	return 0;
}
