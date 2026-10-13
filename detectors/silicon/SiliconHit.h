#ifndef SILICONHIT_H
#define SILICONHIT_H

#include "TObject.h"

class SiliconHit : public TObject
{
  public:
    SiliconHit();
    SiliconHit(Int_t station, Int_t module, Int_t layer, Int_t stripNumber, Double_t stripAmp);
    virtual ~SiliconHit() {}

    Int_t GetStation() const { return fStation; }
    Int_t GetModule() const { return fModule; }
    Int_t GetLayer() const { return fLayer; }
    Int_t GetStripNumber() const { return fStripNumber; }
    Double_t GetStripAmp() const { return fStripAmp; }

  private:
    Int_t fStation;
    Int_t fModule;
    Int_t fLayer;
    Int_t fStripNumber;
    Double_t fStripAmp;

    ClassDef(SiliconHit, 1)
};

#endif