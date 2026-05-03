#include <stdio.h>

int	global_uninitialized_int;
int	global_zero_int = 0;
static int static_zero_int = 0;
int global_int = 2;
static int static_int = 3;
const int	const_global_int = 21;

int main() {
	static int static_int = 1;
	int	some_uninitialized_int;
	int	some_int = 42;

	printf("hello world\n");
	printf("adresse de global_int ? %p\n",
		&global_int);
	printf("adresse de static_int ? %p\n",
		&static_int);
}