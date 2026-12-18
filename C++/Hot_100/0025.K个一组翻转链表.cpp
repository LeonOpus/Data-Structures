/*
每 k 个节点为一组反转链表，最后不足 k 个节点的一组保留原样。

示例
输入：head = [1,2,3,4,5], k = 2
输出：[2,1,4,3,5]

题目链接：https://leetcode.cn/problems/reverse-nodes-in-k-group/
*/
#include "hot100_example.h"
using namespace std;

// 先找到当前组尾和下一组组头，再反转该组并接回链表。时间 O(n)，额外空间 O(1)。
class Solution
{
public:
public:
    ListNode *reverseKGroup(ListNode *head, int k)
    {
        if (!head)
        {
            return nullptr;
        }
        ListNode *tail = head;
        for (int i = 0; i < k; i += 1)
        {
            if (!tail) // 循环走k步：若中途遇到 nullptr（说明剩余节点不足 k个），直接返回 head，剩余节点保持原顺序。
            {
                return head;
            }
            tail = tail->next;
        }
        ListNode *newHead = reverseRangeListNode(head, tail); // newHead变成2开头 (newHead2指向1)
        head->next = reverseKGroup(tail, k);                  // reverseKGroup(tail, k) 传入的参数 tail 是 3（下一组的起点），reverseKGroup(3, 2)，[3, 5) 做局部翻转，得到 4 -> 3，并返回它自己这一组的头节点 4 。所以就是原来的head此时1指向4,
        return newHead;
    }
    ListNode *reverseRangeListNode(ListNode *head, ListNode *tail)
    {
        if (!head)
        {
            return nullptr;
        }
        ListNode *cur = head;
        ListNode *pre = nullptr;
        while (cur != tail)
        {
            ListNode *node = cur->next;
            cur->next = pre;
            pre = cur;
            cur = node;
        }
        return pre;
    }
};

int main()
{
    Solution sol;
    hot100::ListExample head({1, 2, 3, 4, 5});
    hot100::printList(sol.reverseKGroup(head.head(), 2));
    return 0;
}
