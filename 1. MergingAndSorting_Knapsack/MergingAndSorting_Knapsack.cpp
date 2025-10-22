#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 组合结构体：记录收益与重量
struct Pair {
    int profit;
    int weight;
    Pair(int p = 0, int w = 0) : profit(p), weight(w) {}
};

// 支配性比较：若 a 优于 b，则返回 true
bool dominates(const Pair& a, const Pair& b) {
    return (a.weight <= b.weight && a.profit >= b.profit) &&
           (a.weight < b.weight || a.profit > b.profit);
}

// 对候选集合进行“排序 + 剪枝”
// 即删除所有被支配的组合（Pareto 优化）
vector<Pair> prune(vector<Pair>& L) {
    // 按 weight 升序排序
    sort(L.begin(), L.end(), [](const Pair& a, const Pair& b) {
        if (a.weight == b.weight) return a.profit > b.profit;
        return a.weight < b.weight;
    });

    vector<Pair> pruned;
    int bestProfit = -1;
    for (auto& x : L) {
        if (x.profit > bestProfit) { // 非支配解
            pruned.push_back(x);
            bestProfit = x.profit;
        }
    }
    return pruned;
}

// 合并两个已剪枝集合
vector<Pair> mergeSets(const vector<Pair>& A, const vector<Pair>& B, int C) {
    vector<Pair> merged;
    merged.reserve(A.size() * B.size());

    for (auto& a : A) {
        for (auto& b : B) {
            int w = a.weight + b.weight;
            int p = a.profit + b.profit;
            if (w <= C) merged.emplace_back(p, w);
        }
    }
    return prune(merged);
}

// 分治求解主函数
int mergingAndSortingKnapsack(const vector<int>& profit, const vector<int>& weight, int C) {
    int n = profit.size();
    int mid = n / 2;

    // Step 1: 分为两组
    vector<int> leftProfit(profit.begin(), profit.begin() + mid);
    vector<int> leftWeight(weight.begin(), weight.begin() + mid);
    vector<int> rightProfit(profit.begin() + mid, profit.end());
    vector<int> rightWeight(weight.begin() + mid, weight.end());

    // Step 2: 枚举每组的所有子集
    auto genSubsets = [&](const vector<int>& p, const vector<int>& w) {
        vector<Pair> subset;
        int n = p.size();
        int total = 1 << n;
        subset.reserve(total);
        for (int mask = 0; mask < total; ++mask) {
            int psum = 0, wsum = 0;
            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i)) {
                    psum += p[i];
                    wsum += w[i];
                }
            }
            if (wsum <= C)
                subset.emplace_back(psum, wsum);
        }
        return prune(subset);
    };

    vector<Pair> A = genSubsets(leftProfit, leftWeight);
    vector<Pair> B = genSubsets(rightProfit, rightWeight);

    // Step 3: 合并
    vector<Pair> finalSet = mergeSets(A, B, C);

    // Step 4: 选取最优解
    int best = 0;
    for (auto& x : finalSet)
        if (x.weight <= C)
            best = max(best, x.profit);

    return best;
}

// 示例主程序
int main() {
    // 示例：与论文例子类似
    int C = 10;
    vector<int> profit = {8, 5, 4, 3};
    vector<int> weight = {6, 4, 3, 2};

    cout << "Running Merging and Sorting based Knapsack Algorithm..." << endl;

    int best = mergingAndSortingKnapsack(profit, weight, C);

    cout << "Knapsack Capacity = " << C << endl;
    cout << "Optimal Profit = " << best << endl;

    system("pause");

    return 0;
}
