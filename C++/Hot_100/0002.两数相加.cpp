/*
两个链表按个位在前的顺序表示非负整数，返回同样顺序的和。

示例
输入：l1 = [2,4,3], l2 = [5,6,4]
输出：[7,0,8]

题目链接：https://leetcode.cn/problems/add-two-numbers/
*/
#include "hot100_example.h"
using namespace std;

// 对齐两条链的当前位，加上上一步的进位。遍历结束后还要检查是否有剩余进位。
// 时间 O(max(m,n))，额外空间 O(1)，不计结果链表。
class Solution
{
public:
    ListNode *addTwoNumbers(ListNode *l1, ListNode *l2)
    {
        ListNode *dummy = new ListNode(0);
        ListNode *cur = dummy;
        int sum = 0;
        int carry = 0;
        int quotient = 0;
        int remainder = 0;
        while (l1 && l2)
        {
            sum = l1->val + l2->val + carry;
            remainder = sum % 10;
            quotient = sum / 10;
            ListNode *node = new ListNode(remainder);
            cur->next = node;
            cur = cur->next;
            l1 = l1->next;
            l2 = l2->next;
            carry = quotient;
        }
        while (l1)
        {
            sum = l1->val + carry;
            remainder = sum % 10;
            quotient = sum / 10;
            ListNode *node = new ListNode(remainder);
            cur->next = node;
            cur = cur->next;
            l1 = l1->next;
            carry = quotient;
        }
        while (l2)
        {
            sum = l2->val + carry;
            remainder = sum % 10;
            quotient = sum / 10;
            ListNode *node = new ListNode(remainder);
            cur->next = node;
            cur = cur->next;
            l2 = l2->next;
            carry = quotient;
        }
        if (carry > 0)
        {
            ListNode *node = new ListNode(carry);
            cur->next = node;
            cur = cur->next;
        }
        ListNode *result = dummy->next;
        delete dummy;
        dummy = nullptr;
        return result;
    }
};

int main()
{
    Solution sol;
    hot100::ListExample l1({2, 4, 3});
    hot100::ListExample l2({5, 6, 4});
    ListNode *result = sol.addTwoNumbers(l1.head(), l2.head());
    hot100::printList(result);
    hot100::deleteList(result);
    return 0;
}
