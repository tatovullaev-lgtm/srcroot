#pragma once
#include <array>
#include <map>
#include <set>
#include <utility>
#include <vector>
#include <cstddef>

namespace silcore {

struct StripHit {
    int strip;    // номер стрипа 0..639
    double amp;   // амплитуда
    int module;   // 0 или 1
    int layer;    // 0 = p-сторона, 1 = n-сторона
};

using BadStrips = std::map<std::pair<int, int>, std::set<int>>;

struct Cluster {
    int station;
    int module;
    int layer;
    int nStrips;        // число стрипов в кластере
    double sumAmp;      // сумма амплитуд
    double meanAmp;     // sumAmp / nStrips
    double cog;         // центр тяжести в номерах стрипов: сумма(стрип*amp)/сумма(amp)
    double x;
    double xPrime;
    double xPrimeProj;
};

inline constexpr double kPitchP = 0.0095;      // pitchPSide
inline constexpr double kPitchN = 0.0102902;   // pitchNSide
inline constexpr double kModuleSize = 6.0705;  // xModuleSize
inline constexpr double kModShiftM1[4] = {5.998, 5.9995, 5.983, 5.986};  // XModShift_M1, индекс = station

inline bool IsBad(const BadStrips& b, int m, int l, int s)
{
    auto it = b.find({m, l});
    return it != b.end() && it->second.count(s) > 0;
}

inline std::array<BadStrips, 4> BadStripsAngelina() {
    std::array<BadStrips, 4> badStrips;
    badStrips[0][{0,0}] = {276, 513};
    badStrips[0][{0,1}] = {77, 78, 181, 182, 259, 291, 292};
    badStrips[0][{1,0}] = {73,74,75,91,92,97,98,123,124,216,217,218,219,220,221,420,523,524,587,588};
    badStrips[0][{1,1}] = {80,81,124,125,263,264,356,357,381,382,189};
    badStrips[1][{0,0}] = {41,42,137,138,180,181,283,284,392,393,413,431,432,436,517,564};
    badStrips[1][{0,1}] = {20,209,210,247,248,329,330,351,352,353,354,626,627};
    badStrips[1][{1,0}] = {9,435,508};
    badStrips[1][{1,1}] = {196,279,280,327,328,329,545,589};
    badStrips[2][{0,0}] = {23,24,128,129,130,162,163,164,165,166,167,168,184,185,186,187,188,
                       261,262,355,356,361,362,373,382,383,410,411,522,523,551,581,582,585,
                       586,587,588,589,590,591,592};
    badStrips[2][{0,1}] = {232,285,286,369,402,403,415,416,417,554,578,579,627};
    badStrips[2][{1,0}] = {34,35,164,460,512};
    badStrips[2][{1,1}] = {15,113,114,123,188,189,190,212,352,353,354,355,600,601};
    badStrips[3][{0,0}] = {119,21,22,23,24,172,278,349,436,516};
    badStrips[3][{0,1}] = {28,34,36,37,38,279,280,284,285,286,345,495,504,505,532,536,540,
                       598,599,603,606,609};
    badStrips[3][{1,0}] = {75,76,83,170,171,248,249,398,399,575,576,617,625,635,637,638};
    badStrips[3][{1,1}] = {15,16,53,54,367,368,456,457,574,575,617,618,628,629,630,632,634,
                       635,636,637,638,639};
    return badStrips;
}

inline const std::array<BadStrips, 4>& BadStripsAngelinaRef()
{
    static const auto badStrips = BadStripsAngelina();
    return badStrips;
}

inline int DeadBetween(const BadStrips& b, int m, int l, int from, int to)
{
    int deadStripsBetween = 0;
    for (int s = from + 1; s < to; s++) {
        if (IsBad(b, m, l, s))
            deadStripsBetween++;
    }
    return deadStripsBetween;
}


inline void FillDeadStrips(std::vector<StripHit>& hits, const BadStrips& bad)
{
    size_t i = 0;
    while (i < hits.size()) {
        int currentMod   = hits[i].module;
        int currentLayer = hits[i].layer;
        int currentStrip = hits[i].strip;
        size_t j = i + 1;
        while (j < hits.size() && !(hits[j].module == currentMod && hits[j].layer == currentLayer)) j++;

        if (j < hits.size()) {
            int nextStrip = hits[j].strip;
            int gap = nextStrip - currentStrip - 1;
            if (gap >= 1 && gap <= 3) {
                bool allBad = true;
                for (int strip = currentStrip + 1; strip < nextStrip; strip++) {
                    if (!IsBad(bad, currentMod, currentLayer, strip)) {
                        allBad = false;
                        break;
                    }
                }
                if (allBad) {
                    double leftAmp  = hits[i].amp;
                    double rightAmp = hits[j].amp;
                    std::vector<StripHit> toAdd;

                    if (gap == 1) {
                        toAdd.push_back({currentStrip + 1, (leftAmp + rightAmp) / 2.0, currentMod, currentLayer});
                    }
                    else if (gap == 2) {
                        toAdd.push_back({currentStrip + 1, (2.0/3.0)*leftAmp + (1.0/3.0)*rightAmp, currentMod, currentLayer});
                        toAdd.push_back({currentStrip + 2, (1.0/3.0)*leftAmp + (2.0/3.0)*rightAmp, currentMod, currentLayer});
                    }
                    hits.insert(hits.begin() + i + 1, toAdd.begin(), toAdd.end());
                    i += toAdd.size() + 1;
                } else i++;
            } else i++;
        } else i++;
    }
}

inline Cluster MakeCluster(int station, int module, int layer, int n, double num, double den)
{
  Cluster cluster{};
  double clusterCoG = num / den;
  double clusterMeanAmp = den / n;
  double clusterX = 0.0, clusterXprime_proj = 0.0, clusterXprime = 0.0;

  if (layer == 0) {
      clusterX = kPitchP * clusterCoG;

      if (module == 1) { //geom shift for module=1
      clusterX = -clusterX + kModuleSize + kModShiftM1[station]; // XModShift with Yrotation (minus clusterX)
      }
  } else if (layer == 1) {
      clusterXprime = kPitchN * (640 - clusterCoG);// нумерация отличается для наклонной координаты

      if (module == 1) { //geom shift for module=1

          clusterXprime = -clusterXprime + kModuleSize + kModShiftM1[station];// XModShift with Yrotation (minus clusterXprime)
      }

      if (clusterCoG > 587) {
      clusterXprime_proj = (639 - clusterCoG) * kPitchN / 2;
      } else if (clusterCoG < 52) {
      clusterXprime_proj = (587 - clusterCoG / 2) * kPitchN;
      } else {
      clusterXprime_proj = (613 - clusterCoG) * kPitchN;
      }

      if (module == 1) {//geom shift for module=1
      clusterXprime_proj = -clusterXprime_proj + kModuleSize + kModShiftM1[station];// XModShift with Yrotation (minus clusterXprime_proj)
      }
  }
  cluster.station    = station;
  cluster.module     = module;
  cluster.layer      = layer;
  cluster.nStrips    = n;
  cluster.sumAmp     = den;
  cluster.meanAmp    = clusterMeanAmp;
  cluster.cog        = clusterCoG;
  cluster.x          = clusterX;
  cluster.xPrime     = clusterXprime;
  cluster.xPrimeProj = clusterXprime_proj;
  return cluster;
}

inline std::vector<Cluster> DoClustering(const std::vector<StripHit>& hits, const BadStrips& bad, int station)
{
  std::vector<Cluster> out;
  if (hits.empty()) return out;
  bool clusterIsValid = true;
  int lastInvalidStrip = -1, lastInvalidMod = -1, lastInvalidLayer = -1;
  const int MAX_GAP = 2;
  const int MAX_CLUSTER_SIZE = 10;

  int strip_cyc = 0, module = 0, layer = 0, n = 0;
  double num = 0, den = 0;

  for (size_t i = 0; i < hits.size(); i++) {
    if (!clusterIsValid) {
      if ((hits[i].module  == lastInvalidMod) && (hits[i].layer == lastInvalidLayer) && (hits[i].strip > lastInvalidStrip)) {
      int gap = hits[i].strip - lastInvalidStrip - 1;
      int effectiveGap = gap - DeadBetween(bad, lastInvalidMod, lastInvalidLayer, lastInvalidStrip, hits[i].strip);
      if (effectiveGap <= MAX_GAP) {
        lastInvalidStrip = hits[i].strip;
        continue;
      }
      }
      clusterIsValid = true;
      num = hits[i].strip * hits[i].amp;
      den = hits[i].amp;
      strip_cyc = hits[i].strip;
      module = hits[i].module;
      layer = hits[i].layer;
      n = 1;
      continue;
    }

    if (n == 0) {
      num = hits[i].strip * hits[i].amp;
      den = hits[i].amp;
      strip_cyc = hits[i].strip;
      module = hits[i].module;
      layer = hits[i].layer;
      n = 1;
      clusterIsValid = true;
    } else {
      bool canAddToCluster = false;
      if ((hits[i].module == module) && (hits[i].layer == layer)) {
        if (hits[i].strip > strip_cyc) {
          int gap = hits[i].strip - strip_cyc - 1;
          int effectiveGap = gap - DeadBetween(bad, module, layer, strip_cyc, hits[i].strip);
            if (effectiveGap <= MAX_GAP) {
              if (n < MAX_CLUSTER_SIZE) {
                canAddToCluster = true;
              } else {
                clusterIsValid = false;
                lastInvalidStrip = strip_cyc;
                lastInvalidMod = module;
                lastInvalidLayer = layer;
                  continue;
              }
            }
          }
      }
      if (canAddToCluster) {
        num += hits[i].strip * hits[i].amp;
        den += hits[i].amp;
        strip_cyc = hits[i].strip;
        n++;
      } else {
        if (clusterIsValid && den > 0) {
          out.push_back(MakeCluster(station, module, layer, n, num, den));
        }
        num = hits[i].strip * hits[i].amp;
        den = hits[i].amp;
        strip_cyc = hits[i].strip;
        module = hits[i].module;
        layer = hits[i].layer;
        n = 1;
        clusterIsValid = true;
      }
    }
  }

    if (clusterIsValid && n > 0 && den > 0) {
      out.push_back(MakeCluster(station, module, layer, n, num, den));
    }
  return out;
}

inline double ToBmn(double x, int station)
{
    double shifted = x - 6.3;
    if (station == 0 || station == 2){
      return shifted;
    }
    else{
      return -shifted;
    }
}
}