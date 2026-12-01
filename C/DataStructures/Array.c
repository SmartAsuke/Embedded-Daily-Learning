#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int randomAccess(const int *nums, int size);
int insert(int *nums, int size, int newNum, int index);
int removeItem(int *nums, int size, int index);
int sumArray(const int *nums, int size);
int find(const int *nums, int size, int target);
int *extend(const int *nums, int size, int enlarge);

int main(void)
{
    int nums[10] = {1, 3, 2, 5, 4};
    int size = 5;

    srand((unsigned)time(NULL));

    size = insert(nums, size, 66, 2);
    for (int i = 0; i < size; i++)
        printf("nums[%d]=%d ", i, nums[i]);
    printf("\n");

    size = removeItem(nums, size, 3);
    for (int i = 0; i < size; i++)
        printf("nums[%d]=%d ", i, nums[i]);
    printf("\n");

    printf("sum=%d\n", sumArray(nums, size));
    printf("index of 66=%d\n", find(nums, size, 66));

    int *bigger = extend(nums, size, 5);
    if (bigger == NULL) return 1;

    for (int i = 0; i < size + 5; i++)
        printf("bigger[%d]=%d ", i, bigger[i]);
    printf("\n");

    free(bigger);
    return 0;
}

int randomAccess(const int *nums, int size)
{
    if (size <= 0) return -1;
    return nums[rand() % size];
}

int insert(int *nums, int size, int newNum, int index)
{
    for (int i = size; i > index; i--)
        nums[i] = nums[i - 1];
    nums[index] = newNum;
    return size + 1;
}

int removeItem(int *nums, int size, int index)
{
    for (int i = index; i < size - 1; i++)
        nums[i] = nums[i + 1];
    return size - 1;
}

int sumArray(const int *nums, int size)
{
    int count = 0;
    for (int i = 0; i < size; i++)
        count += nums[i];
    return count;
}

int find(const int *nums, int size, int target)
{
    for (int i = 0; i < size; i++)
        if (nums[i] == target)
            return i;
    return -1;
}

int *extend(const int *nums, int size, int enlarge)
{
    int *res = (int *)malloc(sizeof(int) * (size + enlarge));
    if (res == NULL) return NULL;

    for (int i = 0; i < size; i++)
        res[i] = nums[i];
    for (int i = size; i < size + enlarge; i++)
        res[i] = 0;

    return res;
}