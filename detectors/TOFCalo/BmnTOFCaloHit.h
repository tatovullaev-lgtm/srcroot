#ifndef BMNTOFCALOHit_H
#define BMNTOFCALOHit_H
#include "BmnHit.h"

using namespace std;

class BmnTOFCaloHit : public TObject{
public:
    BmnTOFCaloHit();
    BmnTOFCaloHit(Double_t ELoss1, Double_t ELoss2, Double_t ELoss3, Double_t ELoss4, Int_t Hits, vector <Int_t> chargesTOFCalo3, vector <Int_t> chargesTOFCalo4); 
    //BmnTOFCaloHit(Int_t detID, TVector3 pos, TVector3 dpos, Int_t index);

    vector<Int_t > GetChargesFromTOFCalo3() {
        return chargesInTOFCalo3;
    }
    vector<Int_t > GetChargesFromTOFCalo4() {
        return chargesInTOFCalo4;
    }

    void SetCharge(Double_t ZOutTotal) {
        ZOut = ZOutTotal;
    }
    void SetNHits(Int_t Hits) {
        NHits = Hits;
    }

    Double_t GetZOut() {
        return ZOut;
    }
    Double_t GetEnergyLoss1() {
        return fELoss1;
    }
    Double_t GetEnergyLoss2() {
        return fELoss2;
    }
    Double_t GetEnergyLoss3() {
        return fELoss3;
    }
    Double_t GetEnergyLoss4() {
        return fELoss4;
    }

    Int_t GetNHits() {
        return NHits;
    }

    virtual ~BmnTOFCaloHit();

private:
    vector <Int_t> chargesInTOFCalo4;
    vector <Int_t> chargesInTOFCalo3;
    Double_t fELoss1;
    Double_t fELoss2;
    Double_t fELoss3;
    Double_t fELoss4;
    Double_t ZOut; 
    Int_t NHits;

    ClassDef(BmnTOFCaloHit, 1);
};

#endif /* BMNTOFCaloHit_H */

