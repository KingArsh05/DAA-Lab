#include <iostream>
#include <vector>
using namespace std;

vector<int> bruteForce(string text, string pattern) {
    vector<int> result;
    int n = text.size(), m = pattern.size();
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pattern[j]) j++;
        if (j == m) result.push_back(i);
    }
    return result;
}

vector<int> rabinKarp(string text, string pattern, int prime = 101) {
    vector<int> result;
    int n = text.size(), m = pattern.size();
    int hashText = 0, hashPattern = 0, h = 1, d = 256;

    for (int i = 0; i < m - 1; i++) h = (h * d) % prime;
    for (int i = 0; i < m; i++) {
        hashText = (d * hashText + text[i]) % prime;
        hashPattern = (d * hashPattern + pattern[i]) % prime;
    }

    for (int i = 0; i <= n - m; i++) {
        if (hashText == hashPattern) {
            int j = 0;
            while (j < m && text[i + j] == pattern[j]) j++;
            if (j == m) result.push_back(i);
        }
        if (i < n - m) {
            hashText = (d * (hashText - text[i] * h) + text[i + m]) % prime;
            if (hashText < 0) hashText += prime;
        }
    }
    return result;
}

vector<int> computeLPS(string pattern) {
    int m = pattern.size();
    vector<int> lps(m);
    int len = 0, i = 1;
    while (i < m) {
        if (pattern[i] == pattern[len]) lps[i++] = ++len;
        else if (len != 0) len = lps[len - 1];
        else lps[i++] = 0;
    }
    return lps;
}

vector<int> KMP(string text, string pattern) {
    vector<int> result;
    int n = text.size(), m = pattern.size();
    vector<int> lps = computeLPS(pattern);
    int i = 0, j = 0;
    while (i < n) {
        if (text[i] == pattern[j]) { i++; j++; }
        if (j == m) {
            result.push_back(i - j);
            j = lps[j - 1];
        } else if (i < n && text[i] != pattern[j]) {
            if (j != 0) j = lps[j - 1];
            else i++;
        }
    }
    return result;
}

vector<int> lastOccurrence(string pattern) {
    vector<int> last(256, -1);
    for (int i = 0; i < pattern.size(); i++) last[(unsigned char)pattern[i]] = i;
    return last;
}

vector<int> boyerMoore(string text, string pattern) {
    vector<int> result;
    int n = text.size(), m = pattern.size();
    vector<int> last = lastOccurrence(pattern);

    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[s + j]) j--;
        if (j < 0) {
            result.push_back(s);
            s += (s + m < n) ? m - last[text[s + m]] : 1;
        } else {
            s += max(1, j - last[text[s + j]]);
        }
    }
    return result;
}

int main() {
    string text, pattern;

    cout << "\n\nEnter the main text: ";
    getline(cin, text);

    cout << "Enter the pattern to search: ";
    getline(cin, pattern);

    vector<int> b = bruteForce(text, pattern);
    vector<int> r = rabinKarp(text, pattern);
    vector<int> k = KMP(text, pattern);
    vector<int> m = boyerMoore(text, pattern);

    cout << "\nBrute Force Matches at indices: ";
    for (int x : b) cout << x << " ";
    cout << endl;

    cout << "Rabin-Karp Matches at indices: ";
    for (int x : r) cout << x << " ";
    cout << endl;

    cout << "KMP Matches at indices: ";
    for (int x : k) cout << x << " ";
    cout << endl;

    cout << "Boyer-Moore Matches at indices: ";
    for (int x : m) cout << x << " ";
    cout << "\n\n";

    return 0;
}


