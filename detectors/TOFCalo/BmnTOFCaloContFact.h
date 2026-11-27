// -------------------------------------------------------------------------
// -----                     BmnBdContFact header file                -----
// -------------------------------------------------------------------------


#ifndef BMNTOFCALOCONTFACT_H
#define BMNTOFCALOCONTFACT_H

#include "FairContFact.h"

class FairContainer;

class BmnTOFCaloContFact : public FairContFact {
private:
  void setAllContainers();
public:
  BmnTOFCaloContFact();
  ~BmnTOFCaloContFact() {}
  FairParSet* createContainer(FairContainer*);

  ClassDef( BmnTOFCaloContFact,0) // Factory for all HYP parameter containers
};

#endif  /* !BMNTOFCALOCONTFACT_H */
