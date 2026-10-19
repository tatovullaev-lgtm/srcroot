#include "SiliconRaw2Hit.h"
#include "SiliconIsoForest.h"
SiliconRaw2Hit::SiliconRaw2Hit(const std::vector<BmnSiliconMapping*>& map,
                               unsigned nCalibEvents, double thresholdMult)
    : fNCalib(nCalibEvents)
    , fMult(thresholdMult)
{
    std::vector<silcore::MapLine> lines;
    for (const BmnSiliconMapping* rec : map){
        if (rec == nullptr)
            continue;
        silcore::MapLine m;
        m.serial   = rec->serial;
        m.inverted = rec->inverted;                         
        m.chLow    = rec->channel_low;
        m.chHigh   = rec->channel_high;
        m.station  = rec->station;
        m.module   = rec->module;
        m.layer    = rec->layer;
        lines.push_back(m);
    }
    fLookup = silcore::BuildLookup(lines);

    for (const auto& kv : fLookup) {
        const silcore::Target& t = kv.second;
        SideState& st = fSides[silcore::SideKey{t.station, t.module, t.layer}];
        if (st.noisy.empty())
            st.noisy.assign(silcore::kStrips, false);
    }
}

silcore::Sides SiliconRaw2Hit::AssembleSides(const TClonesArray* adc128) const
{
    std::vector<silcore::Record> records;
    if (!adc128)
        return silcore::Sides{};
    const Int_t n = adc128->GetEntriesFast();
    for (Int_t i = 0; i < n; ++i) {
        const BmnADCDigit* dig = static_cast<const BmnADCDigit*>(adc128->UncheckedAt(i));
        if(dig == nullptr)
            continue;
        const Short_t* v = dig->GetShortValue();
        if (v == nullptr)
            continue;
        silcore::Record r; 
        r.serial = dig->GetSerial(); 
        r.channel = dig->GetChannel();
        r.values.assign(v, v + dig->GetNSamples());
        records.push_back(r);
    }
    return silcore::AssembleEvent(records, fLookup);
}
bool SiliconRaw2Hit::AddCalibEvent(const TClonesArray* adc128)
{
    if (fCalibSeen >= fNCalib) 
        return true;
    const silcore::Sides sides = AssembleSides(adc128);
    for (const auto& kv: sides){
        auto it = fSides.find(kv.first);
        if (it == fSides.end()) 
            continue;
        it->second.calibRaw.push_back(std::vector<double>(kv.second.begin(), kv.second.end()));
    }
    ++fCalibSeen;
    return fCalibSeen >= fNCalib;
}

void SiliconRaw2Hit::FinalizeCalibration()
{
    for(auto& kv : fSides){
        SideState& st = kv.second;
        const int n = st.calibRaw.size();
        if(n == 0)
            continue;
        silcore::CalcPedestalAndNoise(st.calibRaw, n, st.ped, st.noise);
        silcore::CalcSigma(st.calibRaw, n, st.ped, st.noise, st.sigma);
        st.valid = true;
        st.noisy = silcore::FindNoisyIsoForest(st.sigma, 0.03, 1000 * std::get<0>(kv.first) + 100 * std::get<1>(kv.first) + std::get<2>(kv.first));
        silcore::Matrix().swap(st.calibRaw);
    }
    fCalibrated = true;
}

void SiliconRaw2Hit::SetNoisyStrips(int station, int module, int layer, const std::vector<int>& strips)
{
    auto it = fSides.find(silcore::SideKey{station, module, layer});
    if (it == fSides.end())
        return;
    SideState& st = it->second;
    st.noisy.assign(silcore::kStrips, false);
    for (int s: strips){
        if(0 <= s && s < silcore::kStrips){
             st.noisy[s] = true;
        }
    }
}
void SiliconRaw2Hit::FillEvent(const TClonesArray* adc128, TClonesArray* out) const
{
    if (!fCalibrated || out == nullptr)
        return;
    const silcore::Sides sides = AssembleSides(adc128);
    for (const auto& kv : sides){
        const auto it = fSides.find(kv.first);
        if (it == fSides.end() || !it->second.valid)
            continue;
        const SideState& st = it->second;
        const std::vector<double> event(kv.second.begin(), kv.second.end());
        const int layer = std::get<2>(kv.first);
        const auto fired = silcore::FindFired(event, st.ped, st.noise, st.sigma, st.noisy, fMult, layer == 1);
        for (const silcore::Fired& f : fired) {
            new ((*out)[out->GetEntriesFast()]) SiliconHit(std::get<0>(kv.first), std::get<1>(kv.first), layer, f.strip, f.amp);
        }
    }
}