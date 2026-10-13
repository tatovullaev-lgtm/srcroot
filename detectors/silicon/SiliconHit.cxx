#include "SiliconHit.h"

SiliconHit::SiliconHit()
    : fStation(-1)
    , fModule(-1)
    , fLayer(-1)
    , fStripNumber(-1)
    , fStripAmp(0.0)
{}

SiliconHit::SiliconHit(Int_t station, Int_t module, Int_t layer, Int_t stripNumber, Double_t stripAmp)
    : fStation(station)
    , fModule(module)
    , fLayer(layer)
    , fStripNumber(stripNumber)
    , fStripAmp(stripAmp)
{}