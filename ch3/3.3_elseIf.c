#include <stdio.h>

// Binary search function using else-if for multi-way decision
int binary(int x, int v[], int n) {
	int low, high, mid;
	low = 0;
	high = n - 1;
	while (low <= high) {
		mid = (low + high) / 2;
		if (x < v[mid])
			high = mid - 1;
		else if (x > v[mid])
			low = mid + 1;
		else // found match
			return mid;
	}
	return -1;
}

int main() {
	int arr[] = {1, 2, 5, 7, 9, 11, 13};
	int n = sizeof(arr) / sizeof(arr[0]);
	int x = 9;
	int result = binary(x, arr, n);
	if (result != -1)
		printf("%d found at index %d\n", x, result);
	else
		printf("%d not found in array\n", x);
	return 0;
}
