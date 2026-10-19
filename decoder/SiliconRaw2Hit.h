#ifndef SILICONRAW2HIT_H
#define SILICONRAW2HIT_H

#include "BmnADCDigit.h"
#include "BmnSiliconRaw2Digit.h"
#include "SiliconAssemble.h"
#include "SiliconHit.h"
#include "TClonesArray.h"

#include <cstddef>
#include <map>
#include <vector>

class SiliconRaw2Hit
{
  public:
    explicit SiliconRaw2Hit(const std::vector<BmnSiliconMapping*>& map,
                            unsigned nCalibEvents = 1000, double thresholdMult = 4.0);

    std::size_t GetLookupSize() const { return fLookup.size(); }
    const silcore::Lookup& GetLookup() const { return fLookup; }
    silcore::Sides AssembleSides(const TClonesArray* adc128) const;

    bool AddCalibEvent(const TClonesArray* adc128);          // true, когда набрано nCalibEvents событий
    bool IsCalibrationFull() const { return fCalibSeen >= fNCalib; }
    void FinalizeCalibration();
    bool IsCalibrated() const { return fCalibrated; }
    void SetNoisyStrips(int station, int module, int layer, const std::vector<int>& strips);
    void FillEvent(const TClonesArray* adc128, TClonesArray* out) const;   // out: массив SiliconHit

  private:
    struct SideState
    {
        silcore::Matrix calibRaw;
        std::vector<double> ped, noise, sigma;
        std::vector<bool> noisy;
        bool valid = false;
    };
    silcore::Lookup fLookup;
    std::map<silcore::SideKey, SideState> fSides;
    unsigned fNCalib;
    unsigned fCalibSeen = 0;
    double fMult;
    bool fCalibrated = false;
};

#endif