#ifndef BMNGEOTOFCALO_H
#define BMNGEOTOFCALO_H

#include "FairGeoSet.h"

class  BmnTOFCaloGeo : public FairGeoSet {
protected:
  char mod2Name[100];  // name of module
  char ele2Name[100];  // substring for elements in module
  
public:
  BmnTOFCaloGeo();
  ~BmnTOFCaloGeo() {}
  const char* getModule2Name(Int_t);
  const char* getEle2Name(Int_t);
  
  ClassDef(BmnTOFCaloGeo,0) // Class for Hyp
};

#endif  /* !BMNGEOTOFCALO_H */



