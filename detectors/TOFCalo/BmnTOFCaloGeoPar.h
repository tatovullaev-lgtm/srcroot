#ifndef BMNGEOTOFCALOPAR_H
#define BMNGEOTOFCALOPAR_H

#include "FairParGenericSet.h"
#include "TObjArray.h"

class BmnTOFCaloGeoPar : public FairParGenericSet {
public:
  TObjArray      *fGeoSensNodes; /** List of FairGeoNodes for sensitive  volumes */
  TObjArray      *fGeoPassNodes; /** List of FairGeoNodes for passive  volumes */
  
  BmnTOFCaloGeoPar(const char* name="BmnTOFCaloGeoPar",
	     const char* title="TOFCalo Geometry Parameters",
             const char* context="TOFCaloDefaultContext");
  ~BmnTOFCaloGeoPar(void);
  void clear(void);
  void putParams(FairParamList*);
  Bool_t getParams(FairParamList*);
  TObjArray             *GetGeoSensitiveNodes(){return fGeoSensNodes;}
  TObjArray             *GetGeoPassiveNodes(){return fGeoPassNodes;}

 
  
  ClassDef(BmnTOFCaloGeoPar,1)
};

#endif /* !BMNGEOTOFCALOPAR_H */
