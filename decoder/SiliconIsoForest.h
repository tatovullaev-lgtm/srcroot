#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numeric>
#include <random>
#include <vector>

namespace silcore {

// средняя длина пути в двоичном дереве поиска из n точек (как _average_path_length в sklearn)
inline double IsoAvgPath(double n)
{
    if (n <= 1.0)
        return 0.0;
    if (n <= 2.0)
        return 1.0;
    return 2.0 * (std::log(n - 1.0) + 0.5772156649015329) - 2.0 * (n - 1.0) / n;
}

// Одно дерево: возвращает глубину + поправку для каждой точки x[i] (по всем 640 стрипам).
inline void IsoTreeDepths(const std::vector<double>& x, std::vector<double>& depth, std::mt19937_64& rng,
                          int maxSamples, int maxDepth)
{
    const int n = static_cast<int>(x.size());
    // подвыборка без возвращения
    std::vector<int> idx(n);
    std::iota(idx.begin(), idx.end(), 0);
    for (int i = 0; i < maxSamples; ++i) {
        std::uniform_int_distribution<int> d(i, n - 1);
        std::swap(idx[i], idx[d(rng)]);
    }
    std::vector<double> sample(maxSamples);
    for (int i = 0; i < maxSamples; ++i)
        sample[i] = x[idx[i]];

    // строим дерево рекурсивно; узел хранит порог и детей
    struct Node { double thr; int left, right, nSamples; };
    std::vector<Node> nodes;
    std::uniform_real_distribution<double> uni(0.0, 1.0);
    auto build = [&](auto&& self, std::vector<double> vals, int d) -> int {
        const int id = static_cast<int>(nodes.size());
        nodes.push_back({0.0, -1, -1, static_cast<int>(vals.size())});
        if (d >= maxDepth || vals.size() < 2)
            return id;
        const auto mm = std::minmax_element(vals.begin(), vals.end());
        const double lo = *mm.first, hi = *mm.second;
        if (hi <= lo + 1e-7)   // постоянное значение, делить нечего (FEATURE_THRESHOLD в sklearn)
            return id;
        double thr = lo + (hi - lo) * uni(rng);
        if (thr >= hi)
            thr = lo;
        std::vector<double> l, r;
        for (double v : vals)
            (v <= thr ? l : r).push_back(v);
        nodes[id].thr = thr;
        const int li = self(self, std::move(l), d + 1);
        const int ri = self(self, std::move(r), d + 1);
        nodes[id].left = li;
        nodes[id].right = ri;
        return id;
    };
    build(build, sample, 0);

    for (int i = 0; i < n; ++i) {
        int k = 0, d = 0;
        while (nodes[k].left >= 0) {
            k = (x[i] <= nodes[k].thr) ? nodes[k].left : nodes[k].right;
            ++d;
        }
        depth[i] += d + IsoAvgPath(nodes[k].nSamples);
    }
}

// Главная функция: true = шумный стрип.
inline std::vector<bool> FindNoisyIsoForest(const std::vector<double>& sigma, double contamination = 0.03,
                                            std::uint64_t seed = 0, int nTrees = 100)
{
    const int n = static_cast<int>(sigma.size());
    std::vector<bool> noisy(n, false);
    if (n < 2)
        return noisy;
    const int maxSamples = std::min(256, n);
    const int maxDepth = static_cast<int>(std::ceil(std::log2(std::max(maxSamples, 2))));
    std::mt19937_64 rng(seed);
    std::vector<double> depth(n, 0.0);
    for (int t = 0; t < nTrees; ++t)
        IsoTreeDepths(sigma, depth, rng, maxSamples, maxDepth);
    const double denom = nTrees * IsoAvgPath(maxSamples);
    std::vector<double> score(n);
    for (int i = 0; i < n; ++i)
        score[i] = -std::pow(2.0, -depth[i] / denom);

    // порог = процентиль contamination*100 (как np.percentile, линейная интерполяция)
    std::vector<double> s(score);
    std::sort(s.begin(), s.end());
    const double pos = contamination * (n - 1);
    const int lo = static_cast<int>(std::floor(pos));
    const int hi = std::min(lo + 1, n - 1);
    const double offset = s[lo] + (pos - lo) * (s[hi] - s[lo]);
    for (int i = 0; i < n; ++i)
        noisy[i] = (score[i] - offset) < 0.0;
    return noisy;
}

}
