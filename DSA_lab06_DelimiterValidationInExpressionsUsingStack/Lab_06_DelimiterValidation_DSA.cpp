#include <iostream>
#include <stack>
#include <vector>
using namespace std;

bool delimitersOk(const string& expression) {
    stack<char> st;
    int n = expression.size();
    for (int i = 0; i < n; i++) {
        char ch = expression[i];
        if (ch == '(' || ch == '[' || ch == '{') {
            st.push(ch);
        }
        else if (ch == ')') {
            if (!st.empty() && st.top() == '(') {
                st.pop();
            }
            else {
                return false;
            }
        }
        else if (ch == ']') {
            if (!st.empty() &&  st.top() == '[') {
                st.pop();
            }
            else {
                return false;
            }
        }
        else if (!st.empty() && ch == '}') {
            if (st.top() == '{') {
                st.pop();
            }
            else {
                return false;
            }
        }

    }

    if (st.empty()) return true;
    return false;
}

int main()
{
    vector<string> expressions;
    expressions.push_back("a = (f[b] - (c + d)) / 2;");
    expressions.push_back("a = (f[b] - (c + d) / 2;");
    expressions.push_back("a = (f[b) - (c + d]) / 2;");
    expressions.push_back("3 * (a + b)");
    expressions.push_back("f[3 * (a + b)]");
    expressions.push_back("a = f[b + 3");

    for (int i = 0; i < 6; i++) {
        string expr = expressions[i];
        if (delimitersOk(expr)){
            cout << expr << " --> valid\n";
        }
        else {
            cout << expr << " --> invalid\n";
        }
    }

}

/*
a = (f[b] - (c + d)) / 2;
a = (f[b] - (c + d) / 2;
a = (f[b) - (c + d]) / 2;
3 * (a + b)
f[3 * (a + b)]
a = f[b + 3
*/
