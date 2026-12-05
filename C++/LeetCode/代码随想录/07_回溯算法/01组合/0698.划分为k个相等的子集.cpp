/*
给定一个整数数组  nums 和一个正整数 k，找出是否有可能把这个数组分成 k 个非空子集，其总和都相等。
示例 1：
输入： nums = [4, 3, 2, 3, 5, 2, 1], k = 4
输出： True
说明： 有可能将其分成 4 个子集（5），（1,4），（2,3），（2,3）等于总和。
示例 2:
输入: nums = [1,2,3,4], k = 3
输出: false
题目链接：https://leetcode.cn/problems/partition-to-k-equal-sum-subsets/
*/
#include <iostream>
#include <numeric>
#include <vector>
#include <algorithm>
using namespace std;
class Solution
{
public:
    bool canPartitionKSubsets(vector<int> &nums, int k)
    {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if (sum % k != 0)
        {
            return false;
        }
        int target = sum / k;
        sort(nums.begin(), nums.end(), greater<int>()); // 降序排序优化剪枝
        vector<vector<int>> result;
        vector<bool> used(nums.size(), false);
        vector<int> path;
        backtracking(0, nums, k, target, used, path, result);
        return result.size() == k;
    }

    void backtracking(int start, vector<int> &nums, int k, int target, vector<bool> &used, vector<int> &path, vector<vector<int>> &result)
    {
        int currentSum = accumulate(path.begin(), path.end(), 0);
        if (currentSum > target)
        {
            return;
        }
        if (currentSum == target)
        {
            result.push_back(path);
            if (result.size() == k)
            {
                return;
            }

            vector<int> backup = path;
            path.clear();
            backtracking(0, nums, k, target, used, path, result);

            // 如果已经凑齐了 k 个，直接带着结果返回，不要撤回
            if (result.size() == k)
                return;

            // 【关键修复】：如果没凑齐（说明这条路走不通），必须把刚才放进 result 的桶也撤回！
            result.pop_back();
            path = backup;
            return;
        }
        for (int i = start; i < nums.size(); ++i)
        {
            // 【改动 2】：已经凑齐 k 个子集了，直接一路退回，别再继续搜索和 pop_back 了
            if (result.size() == k)
                return;

            if (used[i] == true)
                continue;
            if (currentSum + nums[i] > target)
                continue;
            if (i > 0 && nums[i] == nums[i - 1] && used[i - 1] == false)
                continue;
            path.push_back(nums[i]);
            used[i] = true;
            backtracking(i + 1, nums, k, target, used, path, result);
            used[i] = false;
            path.pop_back();
        }
    }
};
int main()
{
    Solution solution;
    vector<int> nums = {4, 3, 2, 3, 5, 2, 1};
    int k = 4;
    bool result = solution.canPartitionKSubsets(nums, k);
    cout << result << endl;
    return 0;
}