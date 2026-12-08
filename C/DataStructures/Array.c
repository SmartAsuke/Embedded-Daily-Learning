#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ==================== 函数声明 ====================
 * 在 main 之前声明所有自定义函数，
 * 避免 C99 起禁止的“隐式函数声明”问题。
 */

/* 随机访问：返回数组中随机一个元素的值；size <= 0 时返回 -1 */
int randomAccess(const int *nums, int size);

/* 插入元素：在 index 处插入 newNum，返回插入后的新长度 */
int insert(int *nums, int size, int newNum, int index);

/* 删除元素：删除 index 处元素，返回删除后的新长度 */
int removeItem(int *nums, int size, int index);

/* 求和：返回数组前 size 个元素的和 */
int sumArray(const int *nums, int size);

/* 查找：返回 target 第一次出现的索引，找不到返回 -1 */
int find(const int *nums, int size, int target);

/* 扩容：返回一个长度为 size + enlarge 的新数组，
 * 前 size 个元素复制原数组，其余补 0。失败返回 NULL */
int *extend(const int *nums, int size, int enlarge);


int main(void)
{
    /* 物理容量为 10，逻辑长度为 5。
     * 预留额外空间，是为了让 insert 有位置右移元素，
     * 否则会越界写。 */
    int nums[10] = {1, 3, 2, 5, 4};
    int size = 5;

    /* 用当前时间作为随机数种子，避免每次运行 rand() 序列相同 */
    srand((unsigned)time(NULL));

    /* ---------- 插入演示 ----------
     * 在下标 2 处插入 66，长度由 5 变为 6。
     * insert 返回新长度，必须用 size 接住。 */
    size = insert(nums, size, 66, 2);

    /* 按逻辑长度 size 打印，而不是硬编码 6 */
    for (int i = 0; i < size; i++)
        printf("nums[%d]=%d ", i, nums[i]);
    printf("\n");

    /* ---------- 删除演示 ----------
     * 删除下标 3 处的元素，长度由 6 变为 5。 */
    size = removeItem(nums, size, 3);

    for (int i = 0; i < size; i++)
        printf("nums[%d]=%d ", i, nums[i]);
    printf("\n");

    /* ---------- 求和演示 ---------- */
    printf("sum=%d\n", sumArray(nums, size));

    /* ---------- 查找演示 ----------
     * 查找 66 所在下标；若已被删除则返回 -1。 */
    printf("index of 66=%d\n", find(nums, size, 66));

    /* ---------- 扩容演示 ----------
     * 在堆上申请一个长度 size + 5 的新数组，
     * 原数组内容复制过去，新空间补 0。 */
    int *bigger = extend(nums, size, 5);

    /* malloc 可能失败，必须检查返回值 */
    if (bigger == NULL) return 1;

    /* 新数组总长度为 size + 5 */
    for (int i = 0; i < size + 5; i++)
        printf("bigger[%d]=%d ", i, bigger[i]);
    printf("\n");

    /* 释放 extend 内部 malloc 出来的堆内存。
     * 注意：nums 是栈数组，不能 free。 */
    free(bigger);
    return 0;
}


/* 随机访问数组中一个元素
 * 时间复杂度 O(1)
 */
int randomAccess(const int *nums, int size)
{
    /* 防止 size 为 0 时 rand() % 0 触发除零错误 */
    if (size <= 0) return -1;

    /* rand() % size 得到 [0, size-1] 的随机下标 */
    return nums[rand() % size];
}


/* 在下标 index 处插入 newNum
 * 做法：从尾部开始，把 index 及其之后的元素整体右移一位，
 *       空出 index 位置，再写入新值。
 * 前提：调用者必须保证 nums 的物理容量 >= size + 1。
 * 返回值：插入后的新长度 size + 1。
 */
int insert(int *nums, int size, int newNum, int index)
{
    /* i 从 size 开始，表示新元素要放到下标 size 处；
     * 当 i > index 时，把前一个元素搬到当前位置。
     * 这样从后往前搬，不会覆盖尚未搬移的数据。 */
    for (int i = size; i > index; i--)
        nums[i] = nums[i - 1];

    /* 空出的位置写入新元素 */
    nums[index] = newNum;

    /* 返回新长度 */
    return size + 1;
}


/* 删除下标 index 处的元素
 * 做法：把 index 之后的元素整体左移一位，覆盖被删元素。
 * 返回值：删除后的新长度 size - 1。
 */
int removeItem(int *nums, int size, int index)
{
    /* 循环到 size - 1 为止：
     * 当 i = size - 1 时，nums[i + 1] 就是 nums[size]，
     * 若写成 i < size 会越界读。 */
    for (int i = index; i < size - 1; i++)
        nums[i] = nums[i + 1];

    /* 返回新长度；原末尾元素逻辑上已不属于数组 */
    return size - 1;
}


/* 求数组前 size 个元素之和
 * 时间复杂度 O(n)
 */
int sumArray(const int *nums, int size)
{
    int count = 0;
    for (int i = 0; i < size; i++)
        count += nums[i];
    return count;
}


/* 线性查找 target
 * 返回第一次出现的下标；找不到返回 -1。
 * 时间复杂度 O(n)
 */
int find(const int *nums, int size, int target)
{
    for (int i = 0; i < size; i++)
        if (nums[i] == target)
            return i;
    return -1;
}


/* 扩展数组长度
 * 在堆上申请长度为 size + enlarge 的新数组 res，
 * 把原数组前 size 个元素复制过去，剩余位置补 0。
 * 返回新数组指针；malloc 失败返回 NULL。
 * 注意：调用者用完需要 free(res)。
 */
int *extend(const int *nums, int size, int enlarge)
{
    /* 分配新数组：总长度 = 原长度 + 扩展长度 */
    int *res = (int *)malloc(sizeof(int) * (size + enlarge));

    /* 内存分配失败时直接返回 NULL，避免后续空指针写入 */
    if (res == NULL) return NULL;

    /* 复制原数组的 size 个元素 */
    for (int i = 0; i < size; i++)
        res[i] = nums[i];

    /* 扩展出来的新空间初始化为 0 */
    for (int i = size; i < size + enlarge; i++)
        res[i] = 0;

    return res;
}