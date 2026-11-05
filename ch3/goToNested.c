#include <stdio.h>

int main() {
	int a[] = {1, 2, 3, 4};
	int b[] = {7, 8, 2, 10};
	int n = 4, m = 4;
	int i, j;
	int found_flag = 0;

	// Example 1: goto for error handling in nested loops
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			if (a[i] == -1) {
				goto error;
			}
		}
	}

	printf("No error found in array a.\n");

	// Example 2: goto to break out of nested loops when a common element is found
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			if (a[i] == b[j]) {
				found_flag = 1;
				goto found;
			}
		}
	}
	printf("No common element found.\n");
	goto end;

found:
	printf("Common element found: a[%d] == b[%d] == %d\n", i, j, a[i]);

error:
	printf("Error: -1 found in array a.\n");

end:
	return 0;
}
