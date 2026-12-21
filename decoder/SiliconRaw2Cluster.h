#pragma once
class TClonesArray;
class SiliconRaw2Cluster {
    public:
    static void FillEvent(const TClonesArray& hits, TClonesArray& clusters);
};




