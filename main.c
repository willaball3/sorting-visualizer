#include "sorting.c"
#include <time.h>
#include <stdbool.h>

int main()
{
	int len = 10;
	int* nums = genRandNumbers(len);

	printf("GEN ARRAY SUCCESSFUL\n");

	clock_t ti = clock();
	bubbleSort(nums, len);
	clock_t tf = clock();

	printf("Time Elapsed:\t%f\n", (float)(tf - ti) / CLOCKS_PER_SEC);
	
	nums = genRandNumbers(len);
	printf("GEN ARRAY SUCCESSFUL\n");

	ti = clock();
	//mergeSort(nums, 0, len - 1);
	tf = clock();

	printf("SORT SUCCESSFUL\n");

	printf("Time Elapsed:\t%f\n", (float)(tf - ti) / CLOCKS_PER_SEC);
	
	if (IsSorted(nums, len))
	{
		printf("SORTED SUCCESSFUL\n");
	}
	else
	{
		printf("SORTED UNSUCCESSFULLY\n");
	}

	free(nums);

	return 0;
}
