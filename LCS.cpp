#include <iostream>
#include <string>
#include <set>

using namespace std;

string X, Y;
int dp[101][101];

set<string> findLCS(int i, int j) {
    set<string> result;

    if (i == 0 || j == 0) {
        result.insert("");
        return result;
    }

    if (X[i - 1] == Y[j - 1]) {
        set<string> temp = findLCS(i - 1, j - 1);
        for (string s : temp)
            result.insert(s + X[i - 1]);
    }
    else {
        if (dp[i - 1][j] >= dp[i][j - 1]) {
            set<string> temp = findLCS(i - 1, j);
            result.insert(temp.begin(), temp.end());
        }

        if (dp[i][j - 1] >= dp[i - 1][j]) {
            set<string> temp = findLCS(i, j - 1);
            result.insert(temp.begin(), temp.end());
        }
    }
    return result;
}

int main() {
    cout << "Enter string X: ";
    cin >> X;

    cout << "Enter string Y: ";
    cin >> Y;

    int m = X.length();
    int n = Y.length();

    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) {
                dp[i][j] = 0;
            }
            else if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else {
                if (dp[i - 1][j] > dp[i][j - 1])
                    dp[i][j] = dp[i - 1][j];
                else
                    dp[i][j] = dp[i][j - 1];
            }
        }
    }

    cout << "\nLength of LCS: " << dp[m][n] << endl;

    set<string> lcsStrings = findLCS(m, n);

    cout << "All LCS strings:\n";
    for (string s : lcsStrings)
        cout << s << endl;

    return 0;
}
