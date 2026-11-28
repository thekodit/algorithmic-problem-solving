#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<int> values(n);

    for(int i = 0; i < n; i++) {
        std::cin >> values[i];
    }

    int m;
    std::cin >> m;

    for(int i = 0; i < m; i++) {
        int target;
        std::cin >> target;
        
        int left = 0, right = n-1, result = -1;
        while(left <= right) {
            int middle = (left + right) / 2;
            
            if(target == values[middle]) {
                result = middle + 1;
                break;
            } else if(target < values[middle]) {
                right = middle - 1;
            } else {
                left = middle + 1;
            }
        }

        std::cout << result << '\n';
    }

    return 0;
}
