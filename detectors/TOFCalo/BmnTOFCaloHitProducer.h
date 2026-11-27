#ifndef BmnTOFCaloHitProducer_H
#define BmnTOFCaloHitProducer_H

#include "BmnTOFCaloHit.h"
#include "FairMCPoint.h"
#include "FairRunSim.h"
#include "FairTask.h"
#include "Rtypes.h"
#include "TClonesArray.h"

#include <iostream>

using namespace std;

class BmnTOFCaloHitProducer : public FairTask
{
  public:
    BmnTOFCaloHitProducer();
    virtual ~BmnTOFCaloHitProducer();

    virtual InitStatus Init();
    virtual void Exec(Option_t* opt);
    virtual void Finish();

    // void ProcessMCPoints();

  private:
    TString fInputBranchName;
    TString fOutputHitsBranchName;
    TString fOutputHitMatchesBranchName;

    /** Input array of TOFCalo Points **/
    TClonesArray* fBmnTOFCaloPointsArray;   //!

    /** Output array of TOFCalo Hits **/
    TClonesArray* fBmnTOFCaloHitsArray;   //!

    Bool_t fOnlyPrimary;
    Bool_t fUseRealEffects;

    ClassDef(BmnTOFCaloHitProducer, 1);
};

#endif /*  BmnTOFCaloHitProducer_H */
