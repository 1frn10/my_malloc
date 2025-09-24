#include <stdio.h>

#include "my_malloc.h"



int main()
{
	Init_Memory();
	//int* newArray = my_calloc(50, sizeof(int));
	char* newArray = my_malloc(30);

	memset(newArray, "This is a test file written in ascii", )

	return 0;
}