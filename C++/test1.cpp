/*
给定一个只包含 "()[]{}" 六种字符的字符串。
规定它们的优先级由外至内为："{}", "[]", "()"，同一级的可以嵌套，并列。
要求判断给定的字符串是否是合法的括号字串？
例："()", "{((()())())[()]}()" 是合法的。"())", "([])", "())(()" 都是不合法的。
*/
#include <iostream>
#include <stack>
#include <string>
using namespace std;

class Solution
{
private:
    int getPriority(char c)
    {
        if (c == '{' || c == '}')
            return 3;
        if (c == '[' || c == ']')
            return 2;
        if (c == '(' || c == ')')
            return 1;
        return 0;
    }

public:
    bool solution(string s)
    {
        if (s.empty())
        {
            return true;
        }
        stack<char> sta;
        for (int i = 0; i < (int)s.size(); i += 1)
        {
            char ch = s[i];
            if (ch == '(' || ch == '[' || ch == '{')
            {
                if (!sta.empty() && getPriority(ch) > getPriority(sta.top()))
                {
                    return false;
                }
                sta.push(ch);
            }
            else if (ch == ')' || ch == ']' || ch == '}')
            {
                if (sta.empty())
                {
                    return false;
                }
                char element = sta.top();
                sta.pop();
                if (element == '(' && ch != ')')
                    return false;
                if (element == '[' && ch != ']')
                    return false;
                if (element == '{' && ch != '}')
                    return false;
            }
        }
        return sta.empty();
    }
};

int main()
{
    Solution Sol;
    string s = "{((()())())[()]}()"; // 1 (合法)
    string s1 = "())";               // 0 (不合法)
    string s2 = "([])";              // 0 (不合法)
    string s3 = "())(()";            // 0 (不合法)
    cout << Sol.solution(s) << endl;
    cout << Sol.solution(s1) << endl;
    cout << Sol.solution(s2) << endl;
    cout << Sol.solution(s3) << endl;
    return 0;
}