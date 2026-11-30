#include <iostream>
using namespace std; 

int main() {
    int n, m, k, value;
    cin >> n >> m >> k;

    int first;
    cout << "? " << 1 << endl;
    cout.flush();
    cin >> first;

    int l = 1, r = n, mid, mm;
    while(l <= r) {
        mid = (l+r) / 2;
        cout << "? " << mid+1 << endl;
        cout.flush();
        cin >> mm;

        if(mm >= first) {
            l = mid+1;
        } else {
            r = mid-1;
        }
    }

    int ll, rr;
    if(l < n) {
        cout << "? " << l+1 << endl;
        cout.flush();
        cin >> ll;
        cout << "? " << r+1 << endl;
        cout.flush();
        cin >> rr;
    }


    for(int p = 0; p < m; p++) {
        if(p != 0) {
            cin >> k;
        }

        bool flag = false;
        
        int left = 0, right = n, middle;
        if (l < n) {
            if(k == ll) {
                cout << "! "<< l+1 <<endl;
                continue;
            }
            if(k == rr) {
                cout << "! "<< r+1 <<endl;
                continue;
            }

            if(first <= k && k < rr) {
                right = r;
            } else {
                left = l + 1;
            }
        }

        while(left <= right) {
            middle = ((left + right) / 2);
            if(middle == 0) {
                break;
            }

            cout << "? " << middle << endl;
            cout.flush();
            cin >> value;

            if(k == value) {
                cout << "! " << middle << endl;
                flag = true;
                break;
            } else if(k < value) {
                right = middle - 1;
            } else if(k > value) {
                left = middle + 1;
            }
        }

        if(flag == false) {
            cout << "! " << -1 << endl;
        }
    }  
}
