#pragma once
#include "TObject.h" 
class SiliconCluster : public TObject{
private:
    Int_t fStation;
    Int_t fModule;
    Int_t fLayer;
    Int_t fClusterSize;
    Double_t fSumAmp;
    Double_t fMeanAmp;
    Double_t fCoG;
    Double_t fX;
    Double_t fXPrime;
    Double_t fXPrimeProj;
    ClassDef(SiliconCluster, 1)
public:
    SiliconCluster();
    SiliconCluster(Int_t fstation,
        Int_t fmodule,
        Int_t flayer,
        Int_t fclusterSize,
        Double_t fsumAmp,
        Double_t fmeanAmp,
        Double_t fcoG,
        Double_t fx,
        Double_t fxPrime,
        Double_t fxPrimeProj);
    Int_t GetStation() const {return fStation; }
    Int_t GetModule() const {return fModule; }
    Int_t GetLayer() const {return fLayer; }
    Int_t GetClusterSize() const {return fClusterSize; }
    Double_t GetSumAmp() const {return fSumAmp; }
    Double_t GetMeanAmp() const {return fMeanAmp; }
    Double_t GetCoG() const {return fCoG; }
    Double_t GetX() const {return fX; }
    Double_t GetXPrime() const {return fXPrime; }
    Double_t GetXPrimeProj() const {return fXPrimeProj; }
};