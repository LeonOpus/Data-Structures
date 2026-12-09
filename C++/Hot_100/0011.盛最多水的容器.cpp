/*
给定一个长度为 n 的整数数组 height 。有 n 条垂线，第 i 条线的两个端点是 (i, 0) 和 (i, height[i]) 。
找出其中的两条线，使得它们与 x 轴共同构成的容器可以容纳最多的水。
返回容器可以储存的最大水量。
说明：你不能倾斜容器。

示例 1：
输入：[1,8,6,2,5,4,8,3,7]
输出：49
解释：图中垂直线代表输入数组 [1,8,6,2,5,4,8,3,7]。在此情况下，容器能够容纳水（表示为蓝色部分）的最大值为 49。

示例 2：
输入：height = [1,1]
输出：1

题目链接：https://leetcode.cn/problems/container-with-most-water/
*/
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;
class Solution
{
public:
    int maxArea(vector<int> &height)
    {
        int result = 0;
        int length;
        int width;
        int area;
        int left = 0;
        int right = height.size() - 1;
        while (left < right)
        {
            length = right - left;
            width = min(height[left], height[right]);
            area = length * width;
            result = max(result, area);
            if (height[left] < height[right])
            {
                left += 1;
            }
            else if (height[left] >= height[right])
            {
                right -= 1;
            }
        }
        return result;
    };
};
int main()
{
    Solution solution;
    vector<int> height = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    cout << solution.maxArea(height) << endl;
    return 0;
}