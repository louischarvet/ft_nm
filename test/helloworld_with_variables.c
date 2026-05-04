#include <stdio.h>

// section .bss
int	global_uninitialized_int;
int	global_zero_int = 0;
static int file_static_zero_int = 0;

// section .data
int global_int = 2;
static int file_static_int = 3;

// section .rodata
const int	const_global_int = 21;

int main() {
	// static : symbole
	static int main_static_int = 1;

	// Pas parmi les symboles
	const int	const_int = 5;
	int	some_uninitialized_int;
	int	some_int = 42;

	printf("hello world\n");
}