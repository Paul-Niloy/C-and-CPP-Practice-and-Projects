#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, x, k;
    cin >> n >> x >> k;
    vector<long long> v(n);
    vector<long long> vec;
    long long count = 0;
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
        if (v[i] > x)
        {
            count++;
            vec.push_back(v[i]);
        }
    }
    if (count < k)
    {
        cout << "-1\n";
        return 0;
    }
    cout<<vec[k-1]<<"\n";
}