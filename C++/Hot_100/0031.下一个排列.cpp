/*
整数数组的一个 排列  就是将其所有成员以序列或线性顺序排列。

例如，arr = [1, 2, 3] ，以下这些都可以视作 arr 的排列：[1, 2, 3], [1, 3, 2], [2, 1, 3], [2, 3, 1], [3, 1, 2], [3, 2, 1] 。
整数数组的 下一个排列 是指其整数的下一个字典序更大的排列。更正式地，如果数组的所有排列根据其字典顺序从小到大排列在一个容器中，那么数组的 下一个排列 就是在这个有序容器中排在它后面的那个排列。
如果不存在下一个更大的排列，那么这个数组必须重排为字典序最小的排列（即，其元素按升序排列）。

arr = [1, 2, 3] 的下一个排列是 [1, 3, 2] 。
arr = [2, 3, 1] 的下一个排列是 [3, 1, 2] 。
arr = [3, 2, 1] 的下一个排列是 [1, 2, 3] ，因为 [3, 2, 1] 不存在一个字典序更大的排列。
给你一个整数数组 nums ，找出 nums 的下一个排列。

必须 原地 修改，只允许使用额外常数空间。

示例 1：
输入：nums = [1,2,3]
输出：[1,3,2]

示例 2：
输入：nums = [3,2,1]
输出：[1,2,3]

示例 3：
输入：nums = [1,1,5]
输出：[1,5,1]

题目链接：https://leetcode.cn/problems/next-permutation/
*/
#include "hot100_example.h"
#include <algorithm>
using namespace std;

// 从右边找第一个可增大的位置，换成右侧比它大的最小值，然后把后缀恢复为升序。
// 时间 O(n)，额外空间 O(1)。
class Solution
{
public:
    void nextPermutation(vector<int> &nums)
    {
        for (int i = nums.size() - 1; i >= 0; i -= 1)
        {
            for (int j = nums.size() - 1; j > i; j -= 1)
            {
                if (nums[j] > nums[i])
                {
                    swap(nums[i], nums[j]);
                    sort(nums.begin() + i + 1, nums.end());
                    return;
                }
            }
        }
        sort(nums.begin(), nums.end());
    }
};

int main()
{
    Solution sol;
    vector<int> nums = {1, 2, 3};
    sol.nextPermutation(nums);
    hot100::print(nums);
    return 0;
}
