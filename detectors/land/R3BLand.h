/*************************************************************************************
 *
 *         Class R3BLand
 *         
 *  Adopted for BMN strictly following BmnTOFCalo scheme
 *
 ************************************************************************************/

#ifndef R3BLAND_H
#define R3BLAND_H

#include "FairDetector.h"
#include "TClonesArray.h"
#include "TVector3.h"
#include "TLorentzVector.h"
#include "R3BLandPoint.h"
#include "TVirtualMC.h"
#include "TParticle.h"

class R3BLand : public FairDetector
{
  public:

    /** Default constructor **/
    R3BLand();

    /** Standard constructor.
     *@param name    detector name
     *@param active  sensitivity flag
    **/
    R3BLand(const char* name, Bool_t active);

    /** Destructor **/
    virtual ~R3BLand();

    /** Virtual method Initialize **/
    virtual void Initialize();

    virtual void ConstructGeometry(); // СТРОГО СЮДА ДОБАВЛЯЕМ СТРОКУ!

    /** Virtual method ProcessHits **/
    virtual Bool_t ProcessHits(FairVolume* vol = 0);
    virtual Int_t GetDetectorId() { return 33; }

    /** Virtual method EndOfEvent **/
    virtual void EndOfEvent();

    virtual void BeginEvent();

    /** Virtual method Register **/
    virtual void Register();

    /** Accessor to the hit collection **/
    virtual TClonesArray* GetCollection(Int_t iColl) const;

    /** Virtual method Print **/
    virtual void Print(Option_t*) const;

    /** Virtual method Reset **/
    virtual void Reset();

    /** Virtual method CopyClones **/
    virtual void CopyClones(TClonesArray* cl1, TClonesArray* cl2, Int_t offset);

    virtual Bool_t CheckIfSensitive(std::string name);
  
    FairMCPoint* AddHit(Int_t trackID, Int_t detID, TVector3 posIn, TVector3 posOut,
                        TVector3 momIn, Double_t time, Double_t length, Double_t eLoss);

  private:
    Bool_t fIsRegistered; // Флаг-предохранитель от двойной регистрации ветки!
    Int_t          fTrackID;           //!  track index
    Int_t          fVolumeID;          //!  volume id
    Int_t          fPaddleTyp;         //!  номер планки
    TVector3       fPosIn;             //!  position (in)
    TVector3       fPosOut;            //!  position (out)
    TVector3       fMomIn;             //!  momentum (in)
    TVector3       fMomOut;            //!  momentum (out)
    Double32_t     fTime;              //!  time
    Double32_t     fLength;            //!  length
    Double32_t     fELoss;             //!  energy loss
    Int_t          fPosIndex;          //!
    Float_t        fLightYield;        //!  light yield
    TClonesArray*  fLandCollection;    //! Hit collection
          
    // reset all parameters
    void ResetParameters();
    R3BLand(const R3BLand&) = delete;
    R3BLand operator=(const R3BLand&) = delete;

  ClassDef(R3BLand,3) // Задаем версию 2, чтобы ROOT полностью обновил StreamerInfo
}; 

//------------------------------------------------------------------------------------------------------------------------
inline void R3BLand::ResetParameters() 
{
    fTrackID = fVolumeID = 0;
    fPosIn.SetXYZ(0.0, 0.0, 0.0);
    fPosOut.SetXYZ(0.0, 0.0, 0.0);
    fMomIn.SetXYZ(0.0, 0.0, 0.0);
    fMomOut.SetXYZ(0.0, 0.0, 0.0);
    fTime = fLength = fELoss = 0;
    fPosIndex = 0;
    fLightYield = 0;
};
//------------------------------------------------------------------------------------------------------------------------

#endif

