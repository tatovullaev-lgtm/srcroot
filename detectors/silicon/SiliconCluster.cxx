#include "SiliconCluster.h"

SiliconCluster::SiliconCluster():
    fStation(-1),
    fModule(-1),
    fLayer(-1),
    fClusterSize(0),
    fSumAmp(0.0),
    fMeanAmp(0.0),
    fCoG(0.0),
    fX(0.0),
    fXPrime(0.0),
    fXPrimeProj(0.0){}

SiliconCluster::SiliconCluster(Int_t station,
        Int_t module,
        Int_t layer,
        Int_t clusterSize,
        Double_t sumAmp,
        Double_t meanAmp,
        Double_t coG,
        Double_t x,
        Double_t xPrime,
        Double_t xPrimeProj):
    fStation(station),
    fModule(module),
    fLayer(layer),
    fClusterSize(clusterSize),
    fSumAmp(sumAmp),
    fMeanAmp(meanAmp),
    fCoG(coG),
    fX(x),
    fXPrime(xPrime),
    fXPrimeProj(xPrimeProj)
    {}