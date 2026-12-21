#include "SiliconRaw2Cluster.h"
#include "SiliconClusterCore.h"
#include "SiliconHit.h"
#include "TClonesArray.h"
#include "SiliconCluster.h"
#include <array>
#include <vector>

void SiliconRaw2Cluster::FillEvent(const TClonesArray& hits, TClonesArray& clusters)
{
    std::array<std::vector<silcore::StripHit>, 4> hitsByStation{};

    for (int i = 0; i < hits.GetEntriesFast(); ++i) {
        const auto* hit = static_cast<const SiliconHit*>(hits.At(i));
        if (!hit)
            continue;

        const int station = hit->GetStation();
        if (station < 0 || station >= 4)
            continue;

        hitsByStation[station].push_back({
            hit->GetStripNumber(),
            hit->GetStripAmp(),
            hit->GetModule(),
            hit->GetLayer()
        });
    }
    const auto& badStrips = silcore::BadStripsAngelinaRef();

    for (int station = 0; station < 4; ++station) {
        auto& stationHits = hitsByStation[station];
        const auto& stationBadStrips = badStrips[station];

        silcore::FillDeadStrips(stationHits, stationBadStrips);

        for (const auto& c : silcore::DoClustering(stationHits, stationBadStrips, station)) {
            const int index = clusters.GetEntriesFast();
            new (clusters[index]) SiliconCluster(
                c.station, c.module, c.layer, c.nStrips,
                c.sumAmp, c.meanAmp, c.cog,
                c.x, c.xPrime, c.xPrimeProj
            );
        }
    }
}
