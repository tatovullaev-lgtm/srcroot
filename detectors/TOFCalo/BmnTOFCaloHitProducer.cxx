#include "BmnTOFCaloHitProducer.h"
#include "FairRootManager.h"
#include "BmnTOFCaloPoint.h"
#include "TSystem.h"



static Float_t workTime = 0.0;
static int entries = 0;

 BmnTOFCaloHitProducer:: BmnTOFCaloHitProducer()
: fOnlyPrimary(kFALSE), fUseRealEffects(kFALSE){
    fInputBranchName = "TOFCaloPoint";
    fOutputHitsBranchName = "BmnTOFCaloHit";
    fOutputHitMatchesBranchName = "BmnTOFCaloHitMatch";

    fVerbose = 1;
}

 BmnTOFCaloHitProducer::~ BmnTOFCaloHitProducer() {
}

InitStatus  BmnTOFCaloHitProducer::Init() {

    FairRootManager* ioman = FairRootManager::Instance();

    fBmnTOFCaloPointsArray = (TClonesArray*) ioman->GetObject(fInputBranchName);

    fBmnTOFCaloHitsArray = new TClonesArray(fOutputHitsBranchName);
    ioman->Register(fOutputHitsBranchName, "TOFCalo", fBmnTOFCaloHitsArray, kTRUE);

    if (fVerbose) cout << " BmnTOFCaloHitProducer::Init() finished\n\n";
    return kSUCCESS;
}

void  BmnTOFCaloHitProducer::Exec(Option_t* opt) {
    clock_t tStart = clock();
    fBmnTOFCaloHitsArray->Delete();
    BmnTOFCaloPoint* TOFCaloPoint;
    Double_t ELoss1 = 0;
    Double_t ELoss2 = 0;
    Double_t ELoss3 = 0;
    Double_t ELoss4 = 0;
    Int_t NumberofHits = 0;
    vector <Int_t> chargesTOFCalo3;
    vector <Int_t> chargesTOFCalo4;
    
    for (Int_t ipoint = 0; ipoint < fBmnTOFCaloPointsArray->GetEntriesFast(); ipoint++) {
        TOFCaloPoint = (BmnTOFCaloPoint*) fBmnTOFCaloPointsArray->At(ipoint);
        if(TOFCaloPoint->GetStation() == 1){ ELoss1 += TOFCaloPoint->GetEnergyLoss(); }
        else if (TOFCaloPoint->GetStation() == 2) { ELoss2 += TOFCaloPoint->GetEnergyLoss();}
        else if (TOFCaloPoint->GetStation() == 3) { 
            ELoss3 += TOFCaloPoint->GetEnergyLoss();
            chargesTOFCalo3.push_back(TOFCaloPoint->GetCharge());
        }else if (TOFCaloPoint->GetStation() == 4) {
            ELoss4 += TOFCaloPoint->GetEnergyLoss(); 
            chargesTOFCalo4.push_back(TOFCaloPoint->GetCharge());}
        NumberofHits++;
    }
    new ((*fBmnTOFCaloHitsArray)[fBmnTOFCaloHitsArray->GetEntriesFast()])
            BmnTOFCaloHit(ELoss1,ELoss2,ELoss3,ELoss4, NumberofHits,chargesTOFCalo3, chargesTOFCalo4);
    //vector <Double_t> ELoss = {ELoss1, ELoss2, ELoss3, ELoss4};
    
 

    if (!fBmnTOFCaloPointsArray) {
        Error(" BmnTOFCaloHitProducer::Exec()", " !!! Unknown branch name !!! ");
        return;
    }

    if (fVerbose) {
        cout << "  BmnTOFCaloHitProducer::Exec(), Number of BmnTOFCaloPoints = " << fBmnTOFCaloPointsArray->GetEntriesFast() << "\n";
    }

    if (fVerbose) cout << "  BmnTOFCaloHitProducer::Exec() finished\n\n";
    entries++;
    clock_t tFinish = clock();
    workTime += ((Float_t) (tFinish - tStart)) / CLOCKS_PER_SEC;

}


void  BmnTOFCaloHitProducer::Finish()
{
    cout << "Work time of the TOFCalo HitProducer: " << workTime << endl;
}
