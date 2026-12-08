#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<std::string> words(n);
    for (int i = 0; i < n; i++) {
        std::cin >> words[i];
    }

    int m;
    std::cin >> m;

    for (int i = 0; i < m; i++) {
        std::string target;
        std::cin >> target;

        int left = 0, right = n - 1;
        while (right - left > 1) {
            int middle = (left + right) / 2;
            if (target <= words[middle]) {
                right = middle;
            } else {
                left = middle;
            }
        }

        if (words[left] == target) {
            std::cout << left + 1 << '\n';
        } else if (words[right] == target) {
            std::cout << right + 1 << '\n';
        } else {
            std::cout << -1 << '\n';
        }
    }

    return 0;
}
