#pragma once
#include <cmath>
#include <vector>
namespace silcore {

constexpr int kAsics = 5;
constexpr int kAsicCh = 128;
constexpr int kStrips = kAsics * kAsicCh;

using Matrix = std::vector<std::vector<double>>;

struct Fired
{
    int strip;
    double amp;
};


inline double Mean(const std::vector<double>& v)
{
    if(v.empty())
        return 0.0;
    double sum = 0.0;
    for (double x: v)
        sum += x;
    return sum / v.size();
}

inline double Std(const std::vector<double>& v)
{
    if(v.empty())
        return 0.0;
    const double m = Mean(v);
    double sq = 0.0;
    for(double x : v){
        sq += (x - m) * (x - m);
    }
    return std::sqrt(sq / v.size());
}
inline void CalcPedestalAndNoise(const Matrix& raw, int nPds, std::vector<double>& ped, std::vector<double>& noise)
{
    ped.assign(kStrips, 0.0);
    noise.assign(kStrips, 0.0);
    for( int s= 0; s < kStrips; s++){
        std::vector<double> col;
        for (int i =0; i < nPds; i++){
            col.push_back(raw[i][s]);
        }
        const double m = Mean(col);
        const double sd = Std(col);
        std::vector<double> kept;
        for (double x :col){
            if (std::fabs(x - m) < 3 * sd){
                kept.push_back(x);
            }
        }
        ped[s] = Mean(kept);
        noise[s] = Std(kept);
    }

}
inline double CommonMode(const std::vector<double>& event, const std::vector<double>& ped, const std::vector<double>& noise, int asic)
{
    std::vector<double> d;
    for (int ch = 0; ch < kAsicCh; ch++){
        const int s = asic * kAsicCh + ch;
        const double x = event[s] - ped[s];
        if (std::fabs(x) < 3 * noise[s]){
            d.push_back(x);
        }
    }
    return Mean(d);
}
inline void CalcSigma(const Matrix& raw, int nPds, const std::vector<double>& ped, const std::vector<double>& noise, std::vector<double>& sigma)
{
    sigma.assign(kStrips, 0.0);
    std::vector<std::vector<double>> signals(kStrips);
    for (int ev = 0; ev < nPds; ev++){
        for (int a = 0; a < kAsics; a++){
            const double cms = CommonMode(raw[ev], ped, noise, a);
            for (int ch = 0; ch < kAsicCh; ch++){
                const int s = a * kAsicCh + ch;
                const double sig = (raw[ev][s] - cms) - ped[s];
                if (std::fabs(sig) < 3 * noise[s]){
                    signals[s].push_back(sig);
                }
            }
        }
    }
    for (int s = 0; s < kStrips; s++){
        sigma[s] = Std(signals[s]);
    }
}
inline std::vector<Fired> FindFired(const std::vector<double>& event, const std::vector<double>& ped, const std::vector<double>& noise,
                        const std::vector<double>& sigma, const std::vector<bool>& noisy, double mult,  bool negativeSignal = false)
{
    std::vector<Fired> out;
    for (int a = 0; a < kAsics; a++){
        const double cms = CommonMode(event, ped, noise, a);
        for (int ch = 0; ch < kAsicCh; ch++){
            const int s = a * kAsicCh + ch;
            if (noisy[s]){
                continue;
            }
            double sig = (event[s] - ped[s]) - cms;
            if (negativeSignal)
                sig = -sig;
            if (sig > mult * sigma[s]){
                out.push_back({s, sig});
            }
        }

    }
    return out;
}
}