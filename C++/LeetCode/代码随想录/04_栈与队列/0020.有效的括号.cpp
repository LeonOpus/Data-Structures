/*
判断由圆括号、方括号和花括号组成的字符串是否正确闭合。

示例
输入：s = "()"
输出：true

题目链接：https://leetcode.cn/problems/valid-parentheses/
*/
#include <stack>
#include <iostream>
using namespace std;

class Solution
{
public:
    bool isValid(string s)
    {
        if (s.empty())
        {
            return false;
        }

        if (s.size() % 2 != 0)
        {
            return false;
        }
        stack<char> chStack;
        for (char &ch : s)
        {
            if (ch == '{' || ch == '(' || ch == '[')
            {
                chStack.push(ch);
            }
            else if (ch == '}' || ch == ')' || ch == ']')
            {
                if (chStack.empty())
                    return false;
                else if (!chStack.empty())
                {
                    char ch = chStack.top();
                    chStack.pop();
                    if (ch != '{' && ch == '}')
                        return false;
                    if (ch != '(' && ch == ')')
                        return false;
                    if (ch != '[' && ch == ']')
                        return false;
                }
            }
        }
        return chStack.empty();
    }
};

int main()
{
    Solution s;
    cout << s.isValid("()[]{}") << endl;
    cout << s.isValid("(]") << endl;
    cout << s.isValid("([)]") << endl;
    cout << s.isValid("{[]}") << endl;
    return 0;
}