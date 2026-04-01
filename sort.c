#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

// 统一排序函数指针类型
typedef void (*SortFunc)(int[], int);
// 排序结果结构体
typedef struct TestAns
{
    const char *name; // 名称
    double time;      // 耗时
} TestAns;

static void fastSort_internal(int arr[], int n, int left, int right);
void fastSort(int arr[], int n);
void simpleSort(int arr[], int n);
TestAns test_sort(SortFunc sort_func, int n, const char *name);
void maxHeapSort(int arr[], int n);
void buildMaxHeap(int arr[], int n);
void AdjustMaxHeap(int arr[], int n, int k);
void directInsertSort(int arr[], int n);
int binSearch(int arr[], int n, int target);
void shellSort(int arr[], int n);
void minHeapSort(int arr[], int n);
void buildMinHeap(int arr[], int n);
void AdjustMinHeap(int arr[], int n, int k);
void sortResultByCostTime(TestAns arr[], int size, int left, int right);
void bubbleSort(int arr[], int n);
void mergeSort(int arr[], int n);
void mergeSort_internal(int arr[], int left, int right);
void merge(int arr[], int left, int mid, int right);
#define TEST_CNT 8
int main(int argc, char *argv[])
{
    int n = 100; // 默认大小

    // 解析命令行参数，支持 -n <size> 格式
    for (int i = 1; i < argc; i++)
    {
        // 如果是 -n 选项，后面必须跟数值
        if (strcmp(argv[i], "-n") == 0)
        {
            if (i + 1 < argc)
            {
                n = atoi(argv[i + 1]);
                if (n <= 0)
                {
                    printf("数组大小必须大于0，使用默认值 100\n");
                    n = 100;
                }
                i++; // 跳过参数值
            }
            else
            {
                printf("错误：-n 选项需要指定数组大小\n");
                printf("用法: ./sort [-n <数组大小>]\n");
                return 1;
            }
        }
        else
        {
            printf("未知选项: %s\n", argv[i]);
            printf("用法: ./sort [-n <数组大小>]\n");
            return 1;
        }
    }

    printf("=== 排序算法性能测试 ===\n数组大小: %d\n\n", n);

    TestAns res[TEST_CNT];
    res[0] = test_sort(fastSort, n, "快速排序");
    res[1] = test_sort(simpleSort, n, "简单选择排序");
    res[2] = test_sort(maxHeapSort, n, "大顶堆排序");
    res[3] = test_sort(minHeapSort, n, "小顶堆排序");
    res[4] = test_sort(directInsertSort, n, "二分折半插入排序");
    res[5] = test_sort(shellSort, n, "希尔排序");
    res[6] = test_sort(bubbleSort, n, "冒泡排序");
    res[7] = test_sort(mergeSort, n, "归并排序");
    // 根据消耗时间进行排序输出(采用快速排序)
    sortResultByCostTime(res, TEST_CNT, 0, TEST_CNT - 1);
    for (int i = 0; i < TEST_CNT; i++)
    {
        // 左对齐占16个字符宽度，保证对齐输出
        printf("【%-16s】耗时：%.6fs\n", res[i].name, res[i].time);
    }

    return 0;
}

// 统一测试函数
TestAns test_sort(SortFunc sort_func, int n, const char *name)
{
    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL)
    {
        printf("内存分配失败\n");
        return (TestAns){"", 0};
    }

    // 生成相同的随机数组
    static int seeded = 0;
    if (!seeded)
    {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand() % n;
    }

    clock_t start = clock();
    sort_func(arr, n);
    clock_t end = clock();
    double duration = (double)(end - start) / CLOCKS_PER_SEC;

    // 打印前10个元素验证排序
    printf("[%s] 排序结果前10个: ", name);
    for (int i = 0; i < n && i < 10; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
    // printf("\n数组大小: %d\n排序耗时: %.6f 秒\n\n", n, duration);

    free(arr);
    return (TestAns){name, duration};
}
// 快速排序内部实现内部实现
static void fastSort_internal(int arr[], int n, int left, int right)
{
    int orgin_left = left, orgin_right = right;
    // 如果数组为空，或者left==right说明数组只有一个元素，直接返回
    if (n == 0 || left == right)
        return;

    // 将第一个元素作为基准值
    int pivot = arr[left];
    while (left < right)
    {
        // 判断right是否>=povit
        while (left < right && arr[right] >= pivot)
            right--;
        arr[left] = arr[right];
        // 判断left是否<povit
        while (left < right && arr[left] < pivot)
            left++;
        arr[right] = arr[left];
    }
    // 此时left=right,arr[]已经排好序了
    arr[left] = pivot;

    // 递归调用左右两部分[orgin_left...left-1],[left+1...orgin_right]
    fastSort_internal(arr, left - orgin_left, orgin_left, left - 1);
    fastSort_internal(arr, orgin_right - left, left + 1, orgin_right);
    return;
}
// 快速排序
void fastSort(int arr[], int n)
{
    if (n <= 1)
        return;
    fastSort_internal(arr, n, 0, n - 1);
}
// 简单选择排序
void simpleSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int min = i;
        // 在[i+1...n-1]中找到最小值
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[min])
                min = j;
        }
        // min 发生了改变，交换arr[i]和arr[min]
        if (min != i)
        {
            int temp = arr[i];
            arr[i] = arr[min];
            arr[min] = temp;
        }
    }
}
// 堆排序（大顶堆）
void maxHeapSort(int arr[], int n)
{
    // 建立大顶堆
    buildMaxHeap(arr, n);

    for (int i = n - 1; i > 0; --i)
    {
        // 交换大顶堆顶和最后一个元素
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        // 再次调整，此时堆大小已经变成 i 了
        AdjustMaxHeap(arr, i, 0);
    }
}
// 创建大顶堆
void buildMaxHeap(int arr[], int n)
{
    // 数组下标从0开始，最后一个非叶子节点是 (n/2 - 1)
    for (int i = n / 2 - 1; i >= 0; i--)
        AdjustMaxHeap(arr, n, i);
}
// 调整对应节点为大顶堆
void AdjustMaxHeap(int arr[], int n, int k)
{
    // 如果是叶子节点，直接返回
    if (k > n / 2)
        return;
    // 找到当前节点的孩子值最大的一个交换，直到满足curr大于孩子最大值
    // 数组下标从0开始，左孩子是 2k + 1，右孩子是 2k + 2
    for (int i = 2 * k + 1; i < n; i = 2 * i + 1)
    {
        // 因为是完全二叉树，非叶子节点左孩子必存在
        // 比较左右孩子，找到较大的那个
        if (i + 1 < n && arr[i + 1] > arr[i])
            i++; // i指向较大的右孩子
        if (arr[k] > arr[i])
            break; // 已经是大顶堆，直接退出
        else
        {
            // 和大孩子交换
            int temp = arr[i];
            arr[i] = arr[k];
            arr[k] = temp;
            k = i;
        }
    }
    return;
}
// 二分折半插入排序
void directInsertSort(int arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int curr = arr[i];
        // 在[0...i-1]中找到第一个大于curr的下标
        int idx = binSearch(arr, i, curr);
        // 将[idx...i-1]的元素往后移动一个
        for (int j = i - 1; j >= idx; --j)
            arr[j + 1] = arr[j];
        arr[idx] = curr;
    }
}
// 二分查找
int binSearch(int arr[], int n, int target)
{
    int left = 0, right = n - 1;
    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        if (arr[mid] > target)
            right = mid - 1;
        else
            left = mid + 1;
    }
    return left;
}
// 希尔排序
void shellSort(int arr[], int n)
{
    // 定义分割量
    for (int dk = n / 2; dk >= 1; dk /= 2)
    {
        for (int i = dk; i < n; ++i)
        {
            // 如果小于增量子序列的前一个元素，则需要插入
            if (arr[i] < arr[i - dk])
            {
                int curr = arr[i];
                int j;
                for (j = i - dk; j >= 0 && arr[j] > curr; j -= dk)
                    arr[j + dk] = arr[j];
                // arr[j+dk]是原第一个大于curr的元素
                arr[j + dk] = curr;
            }
        }
    }
}
// 小顶堆排序
void minHeapSort(int arr[], int n)
{
    // 构建小顶堆
    buildMinHeap(arr, n);
    for (int i = n - 1; i > 0; --i)
    {
        // 交换arr[0]和最后一个元素
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        // 重构小顶堆
        AdjustMinHeap(arr, i, 0);
    }
}
// 构建小顶堆
void buildMinHeap(int arr[], int n)
{
    // 从0开始的完全二叉树，最后一个非叶子节点为n/2-1;
    for (int i = n / 2 - 1; i >= 0; --i)
    {
        // 从最后一个非叶子节点开始调整每个节点
        AdjustMinHeap(arr, n, i);
    }
}
// 调整小顶堆
void AdjustMinHeap(int arr[], int n, int k)
{
    for (int i = 2 * k + 1; i < n; i = i * 2 + 1)
    {
        // 找到孩子中最小的那个,i指向最小孩子
        int min = arr[i];
        if (i + 1 < n && arr[i + 1] < min)
        {
            min = arr[++i];
        }
        if (arr[k] < min)
            break;
        else
        {
            // 和小孩子交换
            int temp = arr[k];
            arr[k] = arr[i];
            arr[i] = temp;
            k = i;
        }
    }
    return;
}
// 冒泡排序
void bubbleSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
void sortResultByCostTime(TestAns arr[], int size, int left, int right)
{
    int orgin_left = left, orgin_right = right;
    // 如果size为0，或者只有一个元素left==right,说明已经拍好顺序了，直接退出
    if (size == 0 || left == right)
        return;
    // 将第一元素作为基准值
    TestAns pivot = arr[left];
    while (left < right)
    {
        while (left < right && arr[right].time >= pivot.time)
            --right;
        arr[left] = arr[right];

        while (left < right && arr[left].time < pivot.time)
            ++left;
        arr[right] = arr[left];
    }
    // 排序完成此时left==right
    arr[left] = pivot;
    // 递归处理左区间[orgin_left...left-1],右区间[left+1...orgin_right]
    sortResultByCostTime(arr, left - orgin_left, orgin_left, left - 1);
    sortResultByCostTime(arr, orgin_right - left, left + 1, orgin_right);
}
// 归并排序
void mergeSort(int arr[], int n)
{
    // 对数组[0...n-1]进行归并排序
    mergeSort_internal(arr, 0, n - 1);
    return;
}
// 归并排序内部实现
void mergeSort_internal(int arr[], int left, int right)
{
    // 基线条件：left >= right 说明区间只有一个元素，直接返回
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;
    // 分别对左边[left...mid] 右边[mid+1...right]递归调用排序
    mergeSort_internal(arr, left, mid);
    mergeSort_internal(arr, mid + 1, right);
    // 此时左右两部份已经有序，可以进行归并排序
    merge(arr, left, mid, right);
    return;
}
// 归并
void merge(int arr[], int left, int mid, int right)
{
    int len = right - left + 1;
    // 如果区间长度是1，直接返回
    if (len == 1)
        return;
    // 对[left...mid] 和[mid+1...right]两个相邻区间进行归并
    int *temp = (int *)calloc(len, sizeof(int));
    // 复制[left...right]区间到temp中
    for (int i = left; i <= right; ++i)
        temp[i - left] = arr[i];

    // temp是从0开始，左半部分[0...mid-left], 右半部分[mid-left+1...len-1]
    int i = 0;              // 左半部分指针
    int j = mid - left + 1; // 右半部分指针
    int k = left;           // 原数组位置
    int m = mid - left;     // 左半部分结束
    while (i <= m && j < len)
    {
        // 比较temp[i]和temp[j],小的那个填入arr[k]
        if (temp[i] <= temp[j])
            arr[k++] = temp[i++];
        else
            arr[k++] = temp[j++];
    }

    // 此时只有一个半区有剩余元素，将他们填入arr
    while (i <= m)
        arr[k++] = temp[i++];
    while (j < len)
        arr[k++] = temp[j++];

    free(temp);
    return;
}