#pragma once
#include "SiliconCore.h"      
#include <array>
#include <map>
#include <tuple>
#include <utility>
#include <vector>

namespace silcore {
struct MapLine
{
    unsigned serial;   
    int chLow;         
    int chHigh;        
    int station;
    int module;
    int layer;        
    bool inverted;     
};

struct Target
{
    int station;
    int module;
    int layer;
    int asic; 
};
using Lookup = std::map<std::pair<unsigned, int>, Target>;

struct Record                        
{
    unsigned serial;
    int channel;
    std::vector<short> values;
};

using SideKey = std::tuple<int, int, int>;
using SideArray = std::array<short, kStrips>;
using Sides = std::map<SideKey, SideArray>;

inline std::map<std::pair<unsigned, int>, Target> BuildLookup(const std::vector<MapLine>& lines)
{
    std::map<std::pair<unsigned, int>, Target> table;
    for (const MapLine & m : lines){
        for(int ch = m.chLow; ch <= m.chHigh; ++ch){
            const int asic = m.inverted ? (m.chHigh - ch) : (ch - m.chLow);
            table[{m.serial, ch}] = Target{m.station, m.module, m.layer, asic};
        }
    }
    return table;
}
inline Sides AssembleEvent(const std::vector<Record>& records, const Lookup& lookup)
{
    Sides sides;
    for (const Record& r : records){
        const auto it = lookup.find({r.serial, r.channel});
        if (it == lookup.end())
            continue;
        const Target& t = it->second;
        SideArray& arr = sides[SideKey{t.station, t.module, t.layer}];
        if (r.values.size() != static_cast<std::size_t>(kAsicCh))
            continue;
        for (int k = 0; k < kAsicCh; ++k )
            arr[t.asic * kAsicCh +k] = static_cast<short>(r.values[k] / 16);
        
    }
    return sides;
}

}  