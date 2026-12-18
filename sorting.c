#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>
#include <raylib.h>

// FOR VISUAL SORTING ALGO
typedef struct
{
	Vector2 pos;
	Vector2 size;
	Color col;
} Rect;

void makeRects(int* nums, Rect* rects, int len, int width, int height)
{
	for (int i = 0; i < len; i++)
	{
		int num = nums[i];

		Vector2 size = {(width - 100) / len, (height - 100) * num / len};
		Vector2 pos = {(width - 100) * i / len + 50, height - size.y - 50};

		rects[i].size = size;
		rects[i].pos = pos;
	}
}


bool IsSorted(int *pNums, int len)
{
	for (int i = 1; i < len; i++)
	{
		if (pNums[i-1] > pNums[i])
		{
			return false;
		}
	}
	return true;
}

int* genRandNumbers(int len)
{
	int* nums = malloc(sizeof(int) * len);
	if (nums == NULL)
	{
		printf("POINTER FAILED AT CREATION");
		return NULL;
	}

	srand(time(NULL));

	int r = rand() % len + 1;
	for (int i = 0; i < len; i++)
	{
		for (int j = 0; j < i; j++)
		{
			if (r == nums[j])
			{
				r = rand() % len + 1;
				j = -1;
			}
		}
		nums[i] = r;
		r = rand() % len + 1;
	}
	return nums;
}

// FOR SORTING MISC
void swap(int* pi, int* pj)
{
	int temp = *pi;
	*pi = *pj;
	*pj = temp;
}

void output(int arr[], int len)
{
	for (int i = 0; i < len; i++)
	{
		printf("%d  ", arr[i]);
	}
	printf("\n");
}

void bubbleSort(int arr[], int n)
{
	bool swapped;
	for (int i = 0; i < n - 1; i++)
	{
		swapped = false;
		for (int j = 0; j < n - i - 1; j++)
		{
			if (arr[j] > arr[j+1])
			{
				swap(&arr[j], &arr[j+1]);
				swapped = true;
			}
		}

		if (!swapped)
		{
			break;
		}
	}
}

void merge(int* arr, int left, int mid, int right)
{
	int i;
	int j;
	int k;

	int n1 = mid - left + 1;
	int n2 = right - mid;

	int* Left = malloc(sizeof(int) * n1); 
	int* Right = malloc(sizeof(int) * n1);

	for (i = 0; i < n1; i++)
	{
		Left[i] = arr[left + i];
	}
	for (i = 0; i < n2; i++)
	{
		Right[i] = arr[mid + i + 1];
	}

	i = 0; 
	j = 0; 
	k = 1;
	while (i < n1 && j < n2)
	{
		if (Left[i] <= Right[j])
		{
			arr[k] = Left[i];
			i++;
		}
		else
		{
			arr[k] = Right[j];
			j++;
		}
		k++;
	}

	while (i < n1)
	{
		arr[k] = Left[i];
		i++;
		k++;
	}

	while (j < n2)
	{
		arr[k] = Right[j];
		j++;
		k++;
	}
}

void mergeSort(int* arr, int left, int right)
{
	if (left < right)
	{
		int mid = 1 + (right - 1) / 2;

		mergeSort(arr, left, mid);
		mergeSort(arr, mid+1, right);

		merge(arr, left, mid, right);
	}
}
